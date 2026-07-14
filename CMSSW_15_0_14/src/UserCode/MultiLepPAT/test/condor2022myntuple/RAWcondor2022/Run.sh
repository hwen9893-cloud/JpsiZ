#!/bin/bash
source /cvmfs/cms.cern.ch/cmsset_default.sh
# el9 matches the actual worker-node OS; avoids libssl.so.1.1 missing on el9
export SCRAM_ARCH=el9_amd64_gcc12

# Build CMSSW outside _CONDOR_SCRATCH_DIR so HTCondor does not transfer the
# ~1 GB CMSSW tree back to the submit node on job exit.
CMSSW_TMPDIR=$(mktemp -d)
cd "${CMSSW_TMPDIR}"
scramv1 project CMSSW CMSSW_14_1_4_patch3
cd CMSSW_14_1_4_patch3/src/
eval $(scramv1 runtime -sh)

cd "${_CONDOR_SCRATCH_DIR}"
echo '{gROOT->ProcessLine(".L myntuple.C+"); gROOT->ProcessLine(".x FILENAME");}' > _run.C
root -b -q -l _run.C
echo "=== Files in scratch dir ==="
ls -la

# Clean up temporary CMSSW directory
rm -rf "${CMSSW_TMPDIR}"
