void runJobs_NUMBER()
{
    // Compile myntuple.C with ACLiC on the worker node so the resulting shared
    // library is always built for the worker's actual OS/architecture.
    // This avoids the libssl.so.1.1 / el8-vs-el9 mismatch that occurs when a
    // pre-compiled myntuple_C.so is transferred from an el8 submit node to an
    // el9 worker node.

    TChain *chain = new TChain("mkcands/X_data");

    // --- chain->Add() lines inserted at line 12 by SplitAndRun.sh ---
    

    myntuple a(chain);
    a.Loop("output_NUMBER_");
}
