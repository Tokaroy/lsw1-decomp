"""A fresh worktree reuses the primary checkout's build without writing into it."""
import os
import shutil
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools import seed_build as sb


class DepsLogTests(unittest.TestCase):
    def test_prefix_rewrite_keeps_ids_and_relative_paths(self):
        records = [
            ("path", b"src/a.c", 0xFFFFFFFF),
            ("path", b"/donor/src/a.c", 0xFFFFFFFE),
            ("deps", struct.pack("<iIII", 1, 5, 0, 0)),
        ]
        again = sb.parse_deps(sb.encode_deps(4, records))[1]
        self.assertEqual(again, records)
        rewritten = sb.rewrite_prefix(records, b"/donor", b"/work/new")
        self.assertEqual(rewritten[0][1], b"src/a.c")
        self.assertEqual(rewritten[1], ("path", b"/work/new/src/a.c", 0xFFFFFFFE))
        self.assertEqual(sb.parse_deps(sb.encode_deps(4, rewritten))[1][1][1], b"/work/new/src/a.c")

    def test_real_deps_log_roundtrips(self):
        path = Path.home() / "projects/lsw1-decomp/.ninja_deps"
        if not path.is_file():
            self.skipTest("primary checkout has no deps log")
        data = path.read_bytes()
        version, records = sb.parse_deps(data)
        self.assertEqual(sb.parse_deps(sb.encode_deps(version, records))[1], records)
        old = str(Path.home() / "projects/lsw1-decomp").encode()
        rewritten = sb.rewrite_prefix(records, old, old + b"-wt")
        paths = [rec[1] for rec in rewritten if rec[0] == "path"]
        self.assertTrue(any(p.startswith(old + b"-wt/") for p in paths))
        self.assertFalse(any(p.startswith(old + b"/") for p in paths))


class SeedTests(unittest.TestCase):
    def test_seed_reuses_objects_and_does_not_touch_the_donor(self):
        if not shutil.which("ninja") or not shutil.which("gcc"):
            self.skipTest("needs ninja and gcc")
        env = {**os.environ, "GIT_AUTHOR_NAME": "Test", "GIT_AUTHOR_EMAIL": "test@example.com",
               "GIT_COMMITTER_NAME": "Test", "GIT_COMMITTER_EMAIL": "test@example.com"}
        tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, tmp)
        donor = tmp / "donor"
        donor.mkdir()
        subprocess.check_call(["git", "init", "-q"], cwd=donor)
        (donor / "src").mkdir()
        (donor / "src/foo.c").write_text("int foo(void) { return 1; }\n")
        (donor / "build.ninja").write_text(
            "rule cc\n"
            "  command = gcc -c -MD -MF $out.d $in -o $out\n"
            "  depfile = $out.d\n"
            "  deps = gcc\n"
            "build build/GL5E4F/obj/foo.o: cc src/foo.c\n")
        subprocess.check_call(["git", "add", "src/foo.c", "build.ninja"], cwd=donor)
        subprocess.check_call(["git", "commit", "-q", "-m", "test: seed fixture"], cwd=donor, env=env)
        subprocess.check_call(["ninja", "build/GL5E4F/obj/foo.o"], cwd=donor)
        (donor / "build/GL5E4F/note.txt").write_bytes(str(donor).encode() + b"/include/x.h\n")
        (donor / "build/GL5E4F/alias.txt").symlink_to(donor / "src/foo.c")
        before = (donor / "build/GL5E4F/obj/foo.o").read_bytes()
        mtime = (donor / "build/GL5E4F/obj/foo.o").stat().st_mtime_ns
        dest = tmp / "dest"
        subprocess.check_call(["git", "-C", str(donor), "worktree", "add", "--detach", str(dest), "HEAD"])
        status = sb.seed(dest, donor)
        self.assertIn("copied", status)
        self.assertEqual((donor / "build/GL5E4F/obj/foo.o").read_bytes(), before)
        self.assertEqual((donor / "build/GL5E4F/obj/foo.o").stat().st_mtime_ns, mtime)
        self.assertEqual((donor / "src/foo.c").read_text(), "int foo(void) { return 1; }\n")
        obj = dest / "build/GL5E4F/obj/foo.o"
        self.assertNotEqual(obj.stat().st_ino, (donor / "build/GL5E4F/obj/foo.o").stat().st_ino)
        note = (dest / "build/GL5E4F/note.txt").read_bytes()
        self.assertIn(str(dest).encode(), note)
        self.assertNotIn(str(donor).encode(), note)
        self.assertFalse((dest / "build/GL5E4F/alias.txt").is_symlink())
        (dest / "build/GL5E4F/alias.txt").write_text("changed\n")
        self.assertEqual((donor / "src/foo.c").read_text(), "int foo(void) { return 1; }\n")
        dry = subprocess.run(["ninja", "-n", "build/GL5E4F/obj/foo.o"], cwd=dest,
                             capture_output=True, text=True)
        self.assertIn("no work to do", dry.stdout + dry.stderr, dry.stdout + dry.stderr)
        (dest / "src/foo.c").write_text("int foo(void) { return 2; }\n")
        dirty = subprocess.run(["ninja", "-n", "build/GL5E4F/obj/foo.o"], cwd=dest,
                               capture_output=True, text=True)
        self.assertNotIn("no work to do", dirty.stdout + dirty.stderr)


if __name__ == "__main__":
    unittest.main()
