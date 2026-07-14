import FWCore.ParameterSet.Config as cms
import FWCore.ParameterSet.VarParsing as VarParsing
ivars = VarParsing.VarParsing('analysis')

ivars.inputFiles=(
#'/store/user/zhenhu/MuOnia/BPHSkim-v3-Run2018D-12Nov2019_UL2018-v1/210321_010747/0000/BPHSkim_UL_556.root',
#'/store/hidata/HIRun2024A/HIPhysicsRawPrime0/MINIAOD/PromptReco-v1/000/387/748/00000/c574f914-1d52-4ae8-9bcc-12affad8404b.root'
'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/001ac4de-1238-45d4-b306-55c3aabf8dd3.root',
#'root://cms-xrd-global.cern.ch/',
'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/002caad4-3590-4fde-b1d8-bbdfdbaad436.root',
'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/005a2f9c-e714-487e-bf1b-6252ff4d829d.root',
'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/0066159f-fb14-428d-b50b-2f6c183450d1.root',
'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/00ad5426-bd1c-4ccb-8c32-5f7f5dc04f1a.root',
'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/00bb52b1-fa67-4e32-9704-d57828967faf.root',
'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/011f6971-4074-47a5-8c67-e73154cc1e73.root',
#'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/015f6e0e-2262-4d76-8011-4a721aebc812.root',
#'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/01671b12-0506-49b5-894e-40fddff75268.root',
#'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/01aae77a-bd6a-4696-b5c7-6ad68b281366.root',
#'root://cms-xrd-global.cern.ch//store/data/Run2024G/Muon0/MINIAOD/MINIv6NANOv15-v1/110000/020564ce-817c-411c-8db1-b1289eda5913.root',
)

ivars.outputFile='mymultilep.root'
# get and parse the command line arguments
ivars.parseArguments()

### Add Calo muons
#AddCaloMuon = True
AddCaloMuon = False

### Run on MC?
#runOnMC = True
runOnMC = False

### Switching between "hiGenParticles"(pPb MC) and "genParticles" (pp MC)
#HIFormat = True
HIFormat = False

### Include SIM tracks for matching?
UseGenPlusSim = False

### Using pat muon with trigger or not
UsepatMuonsWithTrigger = False

process = cms.Process("mkcands")
process.load("FWCore.MessageService.MessageLogger_cfi")
process.MessageLogger.suppressInfo = cms.untracked.vstring( "mkcands" )
process.MessageLogger.suppressWarning = cms.untracked.vstring( "mkcands" )
#process.MessageLogger.cerr.WARNING = dict(limit = 0)
process.MessageLogger.cerr.FwkReport.reportEvery = 1000

### Set TransientTrackBuilder 
process.load("TrackingTools/TransientTrack/TransientTrackBuilder_cfi")
### Set Geometry/GlobalTag/BField
process.load('Configuration.StandardSequences.GeometryRecoDB_cff')
process.load("Configuration.StandardSequences.Reconstruction_cff")
process.load("Configuration.StandardSequences.MagneticField_AutoFromDBCurrent_cff")


### output module
#process.out = cms.OutputModule("PoolOutputModule",
#    fileName = cms.untracked.string('test.root'),
#    SelectEvents   = cms.untracked.PSet( SelectEvents = cms.vstring('p') ),
#    outputCommands = cms.untracked.vstring('drop *',
#    )
#)
#new comment

### Set maxEvents  -1 means to run all events in root file
process.maxEvents = cms.untracked.PSet(input = cms.untracked.int32(-1))
#process.maxEvents = cms.untracked.PSet(input = cms.untracked.int32(5000))

process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_cff')
from Configuration.AlCa.GlobalTag import GlobalTag

### Set global tag
if runOnMC:
#    process.GlobalTag.globaltag = cms.string( 'START53_V27::All' ) ##pPb
    process.GlobalTag = GlobalTag(process.GlobalTag, '140X_mcRun3_2024_realistic_v26', '') 
else:
#    process.GlobalTag = GlobalTag(process.GlobalTag, '102X_dataRun2_v12', '')
    process.GlobalTag = GlobalTag(process.GlobalTag, '130X_dataRun3_v3', '')
### PoolSource will be ignored when running crab
process.source = cms.Source("PoolSource",
    skipEvents=cms.untracked.uint32(0),
	fileNames = cms.untracked.vstring(ivars.inputFiles)
)

### Set basic filter
process.primaryVertexFilter = cms.EDFilter("GoodVertexFilter",
	vertexCollection = cms.InputTag('offlineSlimmedPrimaryVertices'),
	#vertexCollection = cms.InputTag('offlineSlimmedPrimaryVerticesWithBS'),
	minimumNDOF = cms.uint32(4) ,
	maxAbsZ = cms.double(24),	
	maxd0 = cms.double(2)	
)

process.noscraping = cms.EDFilter("FilterOutScraping",
    applyfilter = cms.untracked.bool(True),
	debugOn = cms.untracked.bool(False),
	numtrack = cms.untracked.uint32(10),
	thresh = cms.untracked.double(0.25)
)

#hwen trigger
process.options = cms.untracked.PSet(
    wantSummary = cms.untracked.bool(True)
)


#added by yik
# PAT Layer 0+1
process.load("PhysicsTools.PatAlgos.patSequences_cff")

process.load("PhysicsTools.PatAlgos.cleaningLayer1.genericTrackCleaner_cfi")
process.cleanPatTracks.checkOverlaps.muons.requireNoOverlaps = cms.bool(False)
process.cleanPatTracks.checkOverlaps.electrons.requireNoOverlaps = cms.bool(False)
from PhysicsTools.PatAlgos.producersLayer1.muonProducer_cfi import *
patMuons.embedTrack = cms.bool(True)
patMuons.embedPickyMuon = cms.bool(False)
patMuons.embedTpfmsMuon = cms.bool(False)
#added by yik


# Common offline event selection
#process.load("HeavyIonsAnalysis.Configuration.collisionEventSelection_cff")

process.filter = cms.Sequence(process.primaryVertexFilter+process.noscraping)
#process.filter = cms.Sequence(process.noscraping)
#process.filter = cms.Sequence(process.PAcollisionEventSelection)

##Producing Gen list with SIM particles
process.genParticlePlusGEANT = cms.EDProducer("GenPlusSimParticleProducer",
        src           = cms.InputTag("g4SimHits"), # use "famosSimHits" for FAMOS
        setStatus     = cms.int32(8),             # set status = 8 for GEANT GPs
        filter        = cms.vstring("pt > 0.0"),  # just for testing (optional)
	    genParticles   = cms.InputTag("genParticles") # original genParticle list
)

### Setup Pat
### Ref: https://twiki.cern.ch/twiki/bin/view/CMSPublic/SWGuidePATMCMatching
process.load("PhysicsTools.PatAlgos.patSequences_cff")
### keep only Pat:: part 
#from PhysicsTools.PatAlgos.patEventContent_cff import *
if HIFormat:
	process.muonMatch.matched = cms.InputTag("hiGenParticles")
	process.genParticlePlusGEANT.genParticles = cms.InputTag("hiGenParticles")

##Using GEN plus SIM list for matching
if UseGenPlusSim:
	process.muonMatch.matched = cms.InputTag("genParticlePlusGEANT")

#process.allLayer1Jets.addJetCorrFactors = False
from PhysicsTools.PatAlgos.tools.trackTools import *######MODIFIED
#from Bfinder.tempTools.trackTools import *######MODIFIED
#process.load( 'PhysicsTools.PatAlgos.mcMatchLayer0.muonMatch_cff' )
if runOnMC:
    makeTrackCandidates(process,              # patAODTrackCands
        label='TrackCands',                   # output collection will be 'allLayer0TrackCands', 'allLayer1TrackCands', 'selectedLayer1TrackCands'
        tracks=cms.InputTag('generalTracks'), # input track collection
    	particleType='pi+',                   # particle type (for assigning a mass)
        preselection='pt > 0.3',              # preselection cut on candidates. Only methods of 'reco::Candidate' are available
        selection='pt > 0.3',                 # Selection on PAT Layer 1 objects ('selectedLayer1TrackCands')
    	isolation={},                         # Isolations to use ('source':deltaR; set to {} for None)
       	isoDeposits=[],
        mcAs='muon'                           # Replicate MC match as the one used for Muons
    );                                        # you can specify more than one collection for this
    ### MC+mcAs+Match/pat_label options
    #process.patTrackCandsMCMatch.matched = cms.InputTag("hiGenParticles")
    process.patTrackCandsMCMatch.resolveByMatchQuality = cms.bool(True)
    process.patTrackCandsMCMatch.resolveAmbiguities = cms.bool(True)
    process.patTrackCandsMCMatch.checkCharge = cms.bool(True)
    process.patTrackCandsMCMatch.maxDPtRel = cms.double(0.5)
    process.patTrackCandsMCMatch.maxDeltaR = cms.double(0.7)
    process.patTrackCandsMCMatch.mcPdgId = cms.vint32(111, 211, 311, 321)
    process.patTrackCandsMCMatch.mcStatus = cms.vint32(1)
    l1cands = getattr(process, 'patTrackCands')
    l1cands.addGenMatch = True

else :
    makeTrackCandidates(process,              # patAODTrackCands
        label='TrackCands',                   # output collection will be 'allLayer0TrackCands', 'allLayer1TrackCands', 'selectedLayer1TrackCands'
        tracks=cms.InputTag('generalTracks'), # input track collection
        particleType='pi+',                   # particle type (for assigning a mass)
        preselection='pt > 0.3',              # preselection cut on candidates. Only methods of 'reco::Candidate' are available
        selection='pt > 0.3',                 # Selection on PAT Layer 1 objects ('selectedLayer1TrackCands')
        isolation={},                         # Isolations to use ('source':deltaR; set to {} for None)
        isoDeposits=[],
        mcAs=None                             # Replicate MC match as the one used for Muons
    );                                        # you can specify more than one collection for this
    l1cands = getattr(process, 'patTrackCands')
    l1cands.addGenMatch = False
from PhysicsTools.PatAlgos.tools.coreTools import *
#from Bfinder.tempTools.tempTools import *######MODIFIED
#from UserCode.MultiLepPAT.tempTools import *######MODIFIED
#removeSpecificPATObjects(process, ['Photons', 'Electrons', 'Taus', 'Jets', 'METs', 'Muons'])######MODIFIED
#removeAllPATObjectsBut(process, ['Muons'])
#removeSpecificPATObjects(process, ['Jets'])



#if not runOnMC :
#	removeMCMatching(process, ['All'] )
	#removeMCMatching(process, ['Photons', 'Electrons', 'Muons', 'Taus', 'Jets', 'METs', 'PFAll', 'PFElectrons', 'PFTaus', 'PFMuons','OOTPhotons'] )


process.load("MuonAnalysis.MuonAssociators.patMuonsWithTrigger_cff")
from MuonAnalysis.MuonAssociators.patMuonsWithTrigger_cff import *
if runOnMC:
	addMCinfo(process)
	process.muonMatch.resolveByMatchQuality = True
changeTriggerProcessName(process, "HLT")
switchOffAmbiguityResolution(process) # Switch off ambiguity resolution: allow multiple reco muons to match to the same trigger muon
###Criterias from Hyunchul's 
process.muonL1Info.maxDeltaR = 0.3
process.muonL1Info.fallbackToME1 = True
process.muonMatchHLTL1.maxDeltaR = 0.3
process.muonMatchHLTL1.fallbackToME1 = True
process.muonMatchHLTL2.maxDeltaR = 0.3
process.muonMatchHLTL2.maxDPtRel = 10.0
process.muonMatchHLTL3.maxDeltaR = 0.1
process.muonMatchHLTL3.maxDPtRel = 10.0
process.muonMatchHLTCtfTrack.maxDeltaR = 0.1
process.muonMatchHLTCtfTrack.maxDPtRel = 10.0
process.muonMatchHLTTrackMu.maxDeltaR = 0.1
process.muonMatchHLTTrackMu.maxDPtRel = 10.0

# Merge muons, calomuons in a single collection for T&P
from RecoMuon.MuonIdentification.calomuons_cfi import calomuons;
process.mergedMuons = cms.EDProducer("CaloMuonMerger",                                                                                                                                                  
    muons     = cms.InputTag("muons"),
    mergeCaloMuons = cms.bool(True),  ### NEEDED TO RUN ON AOD
    caloMuons = cms.InputTag("calomuons"),
    minCaloCompatibility = cms.double(0.6),
    mergeTracks = cms.bool(False),
    tracks = cms.InputTag("generalTracks"),
)
if AddCaloMuon:
    #changeRecoMuonInput(process, "mergedMuons")#Add calo muon to the collection
    #process.patMuons.muonSource = cms.InputTag("mergedMuons")#Need to use the same collection as they are internally entengled
    #process.patMuons.embedCaloMETMuonCorrs = cms.bool(False)
    #process.patMuons.embedTcMETMuonCorrs   = cms.bool(False)

    #Or we change the muonMatch source of our patMuonsWithoutTrigger
    process.patMuonsWithoutTrigger.muonSource = cms.InputTag("mergedMuons")
    process.patMuonsWithoutTriggerMatch = PhysicsTools.PatAlgos.mcMatchLayer0.muonMatch_cfi.muonMatch.clone( src = cms.InputTag("mergedMuons"))
    if runOnMC:
        process.patMuonsWithTriggerSequence.replace(process.patMuonsWithoutTrigger, process.patMuonsWithoutTriggerMatch + process.patMuonsWithoutTrigger)
        process.patMuonsWithoutTrigger.genParticleMatch = 'patMuonsWithoutTriggerMatch'
    process.patDefaultSequence = cms.Sequence(process.mergedMuons*process.patDefaultSequence)

### If MC, minimum of numSoft will be 0, or it will be 4
if runOnMC :
    mynum=0
else :
    mynum=2

### Set MultiLepPAT option
process.mkcands = cms.EDAnalyzer('MultiLepPAT',
        HLTriggerResults = cms.untracked.InputTag("TriggerResults","","HLT"),
        # HLTTriggerSummary = cms.untracked.InputTag("hltTriggerSummaryAOD","","HLT"),
        inputGEN  = cms.untracked.InputTag("genParticles"),
        #VtxSample   = cms.untracked.string('offlinePrimaryVertices'),
        VtxSample   = cms.untracked.string('offlineSlimmedPrimaryVertices'),
        DoJPsiMassConstraint = cms.untracked.bool(True),  #False;
        DoMonteCarloTree = cms.untracked.bool(False),
        MonteCarloParticleId = cms.untracked.int32(20443),
    #   trackQualities = cms.untracked.vstring('loose','tight','highPurity'), #not used so far
        MinNumMuPixHits = cms.untracked.int32(1), #pixel hits, standard cut 1
        MinNumMuSiHits = cms.untracked.int32(5), #strip hits, standard cut 5
        MaxMuNormChi2 = cms.untracked.double(99999),  #bascially remove this cut by change 15 to 99999
        MaxMuD0 = cms.untracked.double(10.0), #not used so far
        MaxMuDxy = cms.untracked.double(0.3), #dxy, standard cut 0.3
        MaxMuDz = cms.untracked.double(20.0), #dz, standard cut 20.0
        MaxJPsiMass = cms.untracked.double(3.5),
        MinJPsiMass = cms.untracked.double(2.7),
        MinNumTrSiHits = cms.untracked.int32(4), #not used so far
        MinMuPt = cms.untracked.double(1.0),  # mupt, standard cut 1.99
    #    MinNumSoft = cms.untracked.int32(0),
    #    MinNumTight = cms.untracked.int32(0),
        MinNumSoft = cms.untracked.int32(mynum),
        MinNumTight = cms.untracked.int32(mynum),
    #   JPsiKKKMaxDR = cms.untracked.double(1.5), #not used so far
    #   XCandPiPiMaxDR = cms.untracked.double(1.5), #not used so far
    #   UseXDr = cms.untracked.bool(False),
    #   JPsiKKKMaxMass = cms.untracked.double(5.6), #not used so far
    #   JPsiKKKMinMass = cms.untracked.double(5.0), #not used so far
        resolvePileUpAmbiguity = cms.untracked.bool(True),
        addXlessPrimaryVertex = cms.untracked.bool(True),
        Debug_Output = cms.untracked.bool(False),

        TriggersForJpsi = cms.untracked.vstring(
            "HLT_Dimuon0_Jpsi3p5_Muon2_v",          # J/psi + extra mu, 最适合 Z+J/psi 拓扑
            "HLT_DoubleMu4_3_Jpsi_v",               # 标准 prompt+displaced J/psi
            "HLT_DoubleMu4_3_LowMass_v",            # Run 3 新路径，覆盖低质量 dimuon
            "HLT_Dimuon25_Jpsi_v",                  # 高 pT prompt J/psi 备份
        ),
        FiltersForJpsi = cms.untracked.vstring(
            "hltVertexmumuFilterJpsiMuon3p5",
            "hltDoubleMu43JpsiDisplacedFiltered",
            "hltDisplacedmumuFilterDoubleMu43LowMass",
            "hltDisplacedmumuFilterDimuon25Jpsis",
        ),

        TriggersForZ = cms.untracked.vstring(
            "HLT_IsoMu24_v",                                   # Z->mumu 主单 mu，未降采样
            "HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_Mass3p8_v",   # Z->mumu 双 mu
            "HLT_Mu50_v",                                      # 高 pT mu 备份
        ),
        FiltersForZ = cms.untracked.vstring(
            "hltL3crIsoL1sSingleMu22L1f0L2f10QL3f24QL3trkIsoFiltered",
            "hltDiMuon178RelTrkIsoFiltered0p4DzFiltered0p2",
            "hltL3fL1sMu22Or25L1f0L2f10QL3Filtered50Q",
        ),
 
        Chi2NDF_Track =  cms.untracked.double(15.0)
)

if HIFormat:
	process.mkcands.GenLabel = cms.InputTag('hiGenParticles')
if UseGenPlusSim:
	process.mkcands.GenLabel = cms.InputTag('genParticlePlusGEANT')
if UsepatMuonsWithTrigger:
	process.mkcands.MuonLabel = cms.InputTag('patMuonsWithTrigger')	


### Set output
process.TFileService = cms.Service("TFileService",
	fileName = cms.string(ivars.outputFile)
)

if runOnMC and UseGenPlusSim:
	process.patDefaultSequence *= process.genParticlePlusGEANT
if UsepatMuonsWithTrigger:
	process.patDefaultSequence *= process.patMuonsWithTriggerSequence

process.p = cms.Path(	
#    process.filter*
#    process.patDefaultSequence*
    process.mkcands
)
#process.e = cms.EndPath(process.out)
process.schedule = cms.Schedule(
	process.p
#	,process.hltAna
#    ,process.e
)
