// Exports Ghidra decompiler output for several functions in one headless run.
// Args: [--create] [--jobs <file>] <timeout-seconds> [<target>=<out-file> ...]
// --jobs: extra target=out lines (blank and '#' lines ignored), so a batch of hundreds
// does not go through the process argument list. Still one decompiler session.
// --create: for a 0x address with no function starting there, create one (in memory only
// under -readOnly) instead of decompiling the function that contains it.
// @category LSW1

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

import java.io.File;
import java.io.FileWriter;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.List;

public class ExportFunctionDecomp extends GhidraScript {
    private boolean create = false;

    private Function findFunction(String target) {
        if (target.startsWith("0x") || target.startsWith("0X")) {
            Address address = toAddr(Long.decode(target));
            Function function = getFunctionAt(address);
            if (function == null && create) {
                disassemble(address);
                function = createFunction(address, null);
            }
            return function != null ? function : getFunctionContaining(address);
        }
        List<Function> matches = getGlobalFunctions(target);
        return matches.isEmpty() ? null : matches.get(0);
    }

    private static void addJob(List<String> jobs, String line) {
        String trimmed = line.trim();
        if (!trimmed.isEmpty() && !trimmed.startsWith("#")) {
            jobs.add(trimmed);
        }
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        int i = 0;
        String jobsFile = null;
        if (i < args.length && args[i].equals("--create")) {
            create = true;
            i++;
        }
        if (i < args.length && args[i].equals("--jobs")) {
            if (i + 1 >= args.length) {
                printerr("Usage: ExportFunctionDecomp.java [--create] [--jobs <file>] <timeout> [<target>=<out-file> ...]");
                return;
            }
            jobsFile = args[i + 1];
            i += 2;
        }
        if (i >= args.length) {
            printerr("Usage: ExportFunctionDecomp.java [--create] [--jobs <file>] <timeout> [<target>=<out-file> ...]");
            return;
        }
        int timeout = Integer.parseInt(args[i]);
        List<String> jobs = new ArrayList<>();
        for (int j = i + 1; j < args.length; j++) {
            addJob(jobs, args[j]);
        }
        if (jobsFile != null) {
            for (String line : Files.readAllLines(java.nio.file.Paths.get(jobsFile))) {
                addJob(jobs, line);
            }
        }
        if (jobs.isEmpty()) {
            printerr("error: no decompile jobs");
            return;
        }
        DecompInterface decompiler = new DecompInterface();
        DecompileOptions options = new DecompileOptions();
        options.grabFromProgram(currentProgram);
        decompiler.setOptions(options);
        decompiler.openProgram(currentProgram);
        try {
            for (String job : jobs) {
                int eq = job.indexOf('=');
                if (eq <= 0) {
                    println("error: bad job (want target=out-file): " + job);
                    continue;
                }
                String target = job.substring(0, eq);
                File outFile = new File(job.substring(eq + 1));
                Function function = findFunction(target);
                if (function == null) {
                    println("error: function not found: " + target);
                    continue;
                }
                DecompileResults results = decompiler.decompileFunction(function, timeout, monitor);
                if (!results.decompileCompleted()) {
                    println("error: decompile failed for " + target + ": " + results.getErrorMessage());
                    continue;
                }
                outFile.getParentFile().mkdirs();
                try (FileWriter writer = new FileWriter(outFile)) {
                    writer.write("/* Ghidra reference output; control flow only, never matching source. */\n");
                    writer.write("/* " + function.getName() + " @ " + function.getEntryPoint()
                        + ", " + function.getBody().getNumAddresses() + " bytes */\n\n");
                    writer.write(results.getDecompiledFunction().getC());
                }
                println("wrote " + outFile.getPath());
            }
        } finally {
            decompiler.dispose();
        }
    }
}
