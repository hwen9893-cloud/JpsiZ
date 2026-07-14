/////////////README////////////////                                                                                                                      
//#1 this block is set a range for numSoftMuons, if you want to use di-muon block you should caution that
//#2 X_One_Tree_->Fill(); modified for numSoftMuons, if you want to use di-muon block you should caution that
// -*- C++ -*-
//
// Package:    MultiLepPAT
// Class:      MultiLepPAT
// 

/**\class MultiLepPAT MultiLepPAT.cc myAnalyzers/MultiLepPAT/src/MultiLepPAT.cc
*/
//
// Original Author:  
//
//

// system include files
#include <memory>
#include "TLorentzVector.h"
// user include files
#include "../interface/MultiLepPAT.h"
#include "../interface/VertexReProducer.h"

#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/Common/interface/TriggerNames.h"

#include "CommonTools/Statistics/interface/ChiSquaredProbability.h"
#include "CommonTools/UtilAlgos/interface/TFileService.h"

#include "DataFormats/Common/interface/Handle.h"
#include "DataFormats/L1GlobalTrigger/interface/L1GlobalTriggerReadoutRecord.h"
#include "DataFormats/Common/interface/TriggerResults.h"
#include "DataFormats/L1GlobalTrigger/interface/L1GtFdlWord.h"
#include "DataFormats/Candidate/interface/VertexCompositeCandidate.h"
#include "DataFormats/Common/interface/RefToBase.h"
#include "DataFormats/Candidate/interface/ShallowCloneCandidate.h"
#include "DataFormats/Candidate/interface/CandMatchMap.h"
#include "DataFormats/Math/interface/Error.h"
#include "DataFormats/Math/interface/LorentzVector.h"
#include "DataFormats/Math/interface/Point3D.h"
#include "DataFormats/Math/interface/Vector3D.h"
#include "DataFormats/PatCandidates/interface/Muon.h"
#include "DataFormats/MuonReco/interface/MuonSelectors.h"
#include "DataFormats/PatCandidates/interface/GenericParticle.h"
#include "DataFormats/Common/interface/ValueMap.h"
#include "DataFormats/TrackReco/interface/DeDxData.h"
#include "DataFormats/Math/interface/Point3D.h"
#include "DataFormats/GeometryCommonDetAlgo/interface/DeepCopyPointer.h"
#include "DataFormats/GeometryVector/interface/GlobalPoint.h"
#include "DataFormats/CLHEP/interface/AlgebraicObjects.h"
#include "DataFormats/CLHEP/interface/Migration.h"

#include "RecoVertex/KinematicFitPrimitives/interface/MultiTrackKinematicConstraint.h"
#include "RecoVertex/KinematicFit/interface/KinematicConstrainedVertexFitter.h"
#include "RecoVertex/AdaptiveVertexFit/interface/AdaptiveVertexFitter.h"
#include "RecoVertex/VertexPrimitives/interface/TransientVertex.h"
#include "RecoVertex/KinematicFit/interface/TwoTrackMassKinematicConstraint.h"
#include "RecoVertex/VertexTools/interface/VertexDistanceXY.h"
#include "Geometry/Records/interface/TrackerDigiGeometryRecord.h"

#include "TrackingTools/TransientTrack/interface/TransientTrackBuilder.h"
#include "TrackingTools/Records/interface/TransientTrackRecord.h"
#include "TrackingTools/TransientTrack/interface/TransientTrack.h"

#include "MagneticField/Engine/interface/MagneticField.h"

//////////This is necessary for lumicalc///////
#include "DataFormats/Luminosity/interface/LumiSummary.h"
#include "DataFormats/Luminosity/interface/LumiDetails.h"
#include "FWCore/Framework/interface/LuminosityBlock.h"
#include "RecoLuminosity/LumiProducer/interface/LumiCorrectionParam.h"
#include "RecoLuminosity/LumiProducer/interface/LumiCorrectionParamRcd.h"

#include "PhysicsTools/RecoUtils/interface/CheckHitPattern.h"

#include "TFile.h"
#include "TTree.h"
#include "TVector3.h"

#include <vector>
#include <utility>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include "DataFormats/MuonReco/interface/MuonSelectors.h"

#include "CLHEP/Matrix/Vector.h"
#include "CLHEP/Matrix/Matrix.h"
#include "CLHEP/Matrix/SymMatrix.h"


#include "TrackingTools/IPTools/interface/IPTools.h"

//added by zhenhu for MuonID
#include "../data/TMVAClassification_BDT.class.C"

//about photon
#include "DataFormats/EgammaCandidates/interface/PhotonFwd.h"
#include "DataFormats/EgammaCandidates/interface/Photon.h"
#include "DataFormats/EgammaCandidates/interface/Conversion.h"
#include "DataFormats/PatCandidates/interface/CompositeCandidate.h"
#include "DataFormats/ParticleFlowCandidate/interface/PFCandidate.h"
#include "DataFormats/VertexReco/interface/VertexFwd.h"
#include "DataFormats/VertexReco/interface/Vertex.h"
#include <boost/foreach.hpp>

#include "DataFormats/PatCandidates/interface/TriggerObjectStandAlone.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h" // xining MINIAOD
#include "DataFormats/HepMCCandidate/interface/GenParticle.h"    // xining MINIAOD

//
// constants, enums and typedefs
//

typedef math::Error < 3 >::type CovarianceMatrix;
typedef ROOT::Math::SVector<double, 3> SVector3;
typedef ROOT::Math::SMatrix<double, 3, 3, ROOT::Math::MatRepSym<double, 3> > SMatrixSym3D;

namespace {
	struct FourMuCutFlowSummary {
		unsigned long long eventsAll = 0;
		unsigned long long eventsPatMuon2 = 0;
		unsigned long long eventsPatMuon4 = 0;
		unsigned long long eventsSoft = 0;
		unsigned long long eventsTight = 0;
		unsigned long long eventsGate = 0;
		unsigned long long muNullTrack = 0;
		unsigned long long muPtFail = 0;
		unsigned long long muChiFail = 0;
		unsigned long long muDxyFail = 0;
		unsigned long long muDzFail = 0;
		unsigned long long muPixFail = 0;
		unsigned long long muStripFail = 0;
		unsigned long long muTypeFail = 0;
		unsigned long long fourMuRawComb = 0;
		unsigned long long fourMuChargePass = 0;
		unsigned long long fourMuVtxFitTried = 0;
		unsigned long long fourMuVtxFitValid = 0;
		unsigned long long fourMuVtxFitInvalid = 0;
		unsigned long long fourMuAdaptiveVtxFitTried = 0;
		unsigned long long fourMuAdaptiveVtxFitValid = 0;
		unsigned long long fourMuAdaptiveVtxFitInvalid = 0;
		unsigned long long fourMuAdaptiveVtxFitException = 0;
		unsigned long long fourMuStored = 0;
		unsigned long long fourMuFailedDebugPrinted = 0;
	};

	FourMuCutFlowSummary gFourMuCutFlow;
}

// constructors and destructor
MultiLepPAT::MultiLepPAT(const edm::ParameterSet & iConfig)
	:hlTriggerResults_(iConfig.getUntrackedParameter < edm::InputTag > ("HLTriggerResults",edm::InputTag("TriggerResults::HLT"))),
	inputGEN_(iConfig.getUntrackedParameter < edm::InputTag > ("inputGEN", edm::InputTag("genParticles"))),
	magneticFieldToken_(esConsumes<MagneticField, IdealMagneticFieldRecord>()),
	theTTBuilderToken_(esConsumes<TransientTrackBuilder, TransientTrackRecord>(edm::ESInputTag("", "TransientTrackBuilder"))),
	vtxSample(iConfig.getUntrackedParameter < std::string > ("VtxSample", std::string("offlinePrimaryVertices"))),
	doMC(iConfig.getUntrackedParameter < bool > ("DoMonteCarloTree", false)),
	MCParticle(iConfig.getUntrackedParameter < int >("MonteCarloParticleId", 20443)),   // 20443 X, 100443 Psi(2S), 9120443  // X from B
	doJPsiMassCost(iConfig.getUntrackedParameter < bool > ("DoJPsiMassConstraint")),
	MuPixHits_c(iConfig.getUntrackedParameter < int >("MinNumMuPixHits", 0)),
	MuSiHits_c(iConfig.getUntrackedParameter < int >("MinNumMuSiHits", 0)),
	MuNormChi_c(iConfig.getUntrackedParameter < double >("MaxMuNormChi2", 1000)),
	MuD0_c(iConfig.getUntrackedParameter < double >("MaxMuD0", 1000)),
	MuDxy_c(iConfig.getUntrackedParameter < double >("MaxMuDxy", 1000)),
	MuDz_c(iConfig.getUntrackedParameter < double >("MaxMuDz", 1000)),
	JMaxM_c(iConfig.getUntrackedParameter < double >("MaxJPsiMass", 4)),
	JMinM_c(iConfig.getUntrackedParameter < double >("MinJPsiMass", 2.2)),
	PiSiHits_c(iConfig.getUntrackedParameter < int >("MinNumTrSiHits", 0)),
    nSoft_c(iConfig.getUntrackedParameter < int >("MinNumSoft", 0)),
    nTight_c(iConfig.getUntrackedParameter < int >("MinNumTight", 0)),
	MuPt_c(iConfig.getUntrackedParameter < double >("MinMuPt", 0)),
	JPiPiDR_c(iConfig.getUntrackedParameter < double >("JPsiKKKMaxDR", 1)),
	XPiPiDR_c(iConfig.getUntrackedParameter < double >("XCandPiPiMaxDR", 1.1)),
	UseXDr_c(iConfig.getUntrackedParameter < bool > ("UseXDr", false)),
	JPiPiMax_c(iConfig.getUntrackedParameter < double >("JPsiKKKMaxMass", 50)),
	JPiPiMin_c(iConfig.getUntrackedParameter < double >("JPsiKKKMinMass", 0)),
	resolveAmbiguity_(iConfig.getUntrackedParameter < bool > ("resolvePileUpAmbiguity", true)),
	addXlessPrimaryVertex_(iConfig.getUntrackedParameter < bool > ("addXlessPrimaryVertex", true)),
	TriggersForJpsi_(iConfig.getUntrackedParameter < std::vector < std::string > >("TriggersForJpsi")),
	FiltersForJpsi_(iConfig.getUntrackedParameter < std::vector < std::string > >("FiltersForJpsi")),
	//TriggersForUpsilon_(iConfig.getUntrackedParameter < std::vector < std::string > >("TriggersForUpsilon")),
	//FiltersForUpsilon_(iConfig.getUntrackedParameter < std::vector < std::string > >("FiltersForUpsilon")),
	
	//added by hwen
	TriggersForZ_(iConfig.getUntrackedParameter < std::vector < std::string > >("TriggersForZ")),
	FiltersForZ_(iConfig.getUntrackedParameter < std::vector < std::string > >("FiltersForZ")),


	Debug_(iConfig.getUntrackedParameter < bool > ("Debug_Output", false)),
	Chi_Track_(iConfig.getUntrackedParameter < double >("Chi2NDF_Track", 10)),
	X_One_Tree_(0),

	runNum(0), evtNum(0), lumiNum(0),  nGoodPrimVtx(0),
	trigRes(0), trigNames(0), L1TT(0), MatchTriggerNames(0), 

	priVtxX(0), priVtxY(0), priVtxZ(0), priVtxXE(0), priVtxYE(0), priVtxZE(0), priVtxChiNorm(0), priVtxChi(0), priVtxCL(0), 

	nMu(0), 
	muPx(0), muPy(0), muPz(0), muD0(0), muD0E(0), muDz(0), muChi2(0), muGlChi2(0), mufHits(0),  
	muFirstBarrel(0), muFirstEndCap(0), muDzVtx(0), muDxyVtx(0),  
	muNDF(0), muGlNDF(0), muPhits(0), muShits(0), muGlMuHits(0), muType(0), muQual(0), 
	muTrack(0), muCharge(0), muIsoratio(0), 
	muIsJpsiTrigMatch(0), /*muIsUpsTrigMatch(0),*/ muIsZTrigMatch(0), munMatchedSeg(0), 
	//added by yik for pat muon id
	muIsPatLooseMuon(0), muIsPatTightMuon(0), muIsPatSoftMuon(0), muIsPatMediumMuon(0), muIsPatHybridMuon(0),
	muUpsVrtxMatch(0), muL3TriggerMatch(0),  //for Maksat trigger match
	//added by zhenhu for MuonID
	muMVAMuonID(0), musegmentCompatibility(0), 

	nMyFourMuon(0), MyFourMuonTrigMatch(0), MyFourMuonMass(0), MyFourMuonMassErr(0), MyFourMuonVtxCL(0), 
	MyFourMuonVtxC2(0), MyFourMuonPx(0), MyFourMuonPy(0), MyFourMuonPz(0), MyFourMuonCTau(0), MyFourMuonCTauErr(0), 
	//////////New vars//////
	My1234JpsiDisXY(0), My1324JpsiDisXY(0), My1423JpsiDisXY(0), My1234JpsiDisZ(0), My1324JpsiDisZ(0), My1423JpsiDisZ(0), 
	MyHitBeforeVrtx(0), MyMissAfterVrtx(0), MyJpsi1HitsBeforeMu12(0), MyJpsi1MissAfterMu12(0), MyJpsi2HitsBeforeMu34(0), 
	MyJpsi2MissAfterMu34(0), MyJpsi3HitsBeforeMu13(0), MyJpsi3MissAfterMu13(0), MyJpsi4HitsBeforeMu24(0), MyJpsi4MissAfterMu24(0), 
	MyJpsi5HitsBeforeMu14(0), MyJpsi5MissAfterMu14(0), MyJpsi6HitsBeforeMu23(0), MyJpsi6MissAfterMu23(0), MyFourMuonChg(0), 
	MyJpsi1CTau_Mu12(0), MyJpsi1CTauErr_Mu12(0), MyJpsi1ChiProb_Mu12(0), MyJpsi2CTau_Mu34(0), MyJpsi2CTauErr_Mu34(0), 
	MyJpsi2ChiProb_Mu34(0), MyJpsi3CTau_Mu13(0), MyJpsi3CTauErr_Mu13(0), MyJpsi3ChiProb_Mu13(0), MyJpsi4CTau_Mu24(0), 
	MyJpsi4CTauErr_Mu24(0), MyJpsi4ChiProb_Mu24(0), MyJpsi5CTau_Mu14(0), MyJpsi5CTauErr_Mu14(0), MyJpsi5ChiProb_Mu14(0), 
	MyJpsi6CTau_Mu23(0), MyJpsi6CTauErr_Mu23(0), MyJpsi6ChiProb_Mu23(0), 

	MyJpsi1Mass_Mu12(0), MyJpsi2Mass_Mu34(0), MyJpsi3Mass_Mu13(0), MyJpsi4Mass_Mu24(0), MyJpsi5Mass_Mu14(0), MyJpsi6Mass_Mu23(0), 
	MyJpsi1MassErr_Mu12(0), MyJpsi2MassErr_Mu34(0), MyJpsi3MassErr_Mu13(0), MyJpsi4MassErr_Mu24(0), MyJpsi5MassErr_Mu14(0), 
	MyJpsi6MassErr_Mu23(0), 

	mybxlumicorr(0), myrawbxlumi(0), 
	////////////////////////  
	MyFourMuonMu1Idx(0), MyFourMuonMu2Idx(0), MyFourMuonMu3Idx(0), MyFourMuonMu4Idx(0), 
	MyFourMuonMu4Px(0), MyFourMuonMu4Py(0), MyFourMuonMu4Pz(0), MyFourMuonMu4fChi2(0), 
	MyFourMuonMu3Px(0), MyFourMuonMu3Py(0), MyFourMuonMu3Pz(0), MyFourMuonMu3fChi2(0), 
	MyFourMuonMu2Px(0), MyFourMuonMu2Py(0), MyFourMuonMu2Pz(0), MyFourMuonMu2fChi2(0), 
	MyFourMuonMu1Px(0), MyFourMuonMu1Py(0), MyFourMuonMu1Pz(0), MyFourMuonMu1fChi2(0), 
	MyFourMuonMu4fNDF(0), MyFourMuonMu3fNDF(0), MyFourMuonMu2fNDF(0), MyFourMuonMu1fNDF(0), 
	MyFourMuonDecayVtxX(0), MyFourMuonDecayVtxY(0), MyFourMuonDecayVtxZ(0), 
	MyFourMuonDecayVtxXE(0), MyFourMuonDecayVtxYE(0), MyFourMuonDecayVtxZE(0), 
	MyFourMuoncosAlpha(0), MyFourMuonFLSig(0), MyFourMuonrVtxMag2D(0), MyFourMuonsigmaRvtxMag2D(0), 
	MyFourMuonTrkIsoOverFourMuSumpt(0), MyFourMuonTrkIsoOverFourMuVectpt(0), 
	MyFourMuonOverlap12(0), MyFourMuonOverlap13(0), MyFourMuonOverlap14(0), MyFourMuonOverlap23(0), MyFourMuonOverlap24(0), 
	MyFourMuonOverlap34(0), MyFourMuonSharedSeg12(0), MyFourMuonSharedSeg13(0), MyFourMuonSharedSeg14(0), 
	MyFourMuonSharedSeg23(0), MyFourMuonSharedSeg24(0), MyFourMuonSharedSeg34(0),
	//photon block
	//new mass contraint block  to be chekced by zhang
	mymass1234JpsiZ(0), 
    mymass1324JpsiZ(0), 
    mymass1423JpsiZ(0), 
    myX1JpsiZChiProb(0), myX2JpsiZChiProb(0), 
    myX3JpsiZChiProb(0), myX4JpsiZChiProb(0), 
    myX5JpsiZChiProb(0), myX6JpsiZChiProb(0), 
	//new mass contraint block
	//JHUMC block
	nxJHUMC(0),
	JHUMC_xPdgId(0), JHUMCDau1PdgId(0), JHUMCDau2PdgId(0),
	JHUMC_xPx(0), JHUMC_xPy(0), JHUMC_xPz(0), JHUMC_xM(0), JHUMC_xChg(0),
	JHUMC_Dau1muPx(0), JHUMC_Dau1muPy(0), JHUMC_Dau1muPz(0), JHUMC_Dau1muM(0), JHUMC_Dau1muChg(0), JHUMC_Dau1muPdgId(0),
	JHUMC_Dau2muPx(0), JHUMC_Dau2muPy(0), JHUMC_Dau2muPz(0), JHUMC_Dau2muM(0), JHUMC_Dau2muChg(0), JHUMC_Dau2muPdgId(0),
	//JHUMC block
    
    //added by hwen
    my4muVtxCL1234JpsiZ(0),myX1Px1234JpsiZ(0), myX1Py1234JpsiZ(0), myX1Pz1234JpsiZ(0), myX1M1234JpsiZ(0),
    myX2Px1234JpsiZ(0), myX2Py1234JpsiZ(0), myX2Pz1234JpsiZ(0), myX2M1234JpsiZ(0),
    my4muVtxCL1324JpsiZ(0),myX3Px1324JpsiZ(0), myX3Py1324JpsiZ(0), myX3Pz1324JpsiZ(0), myX3M1324JpsiZ(0),
    myX4Px1324JpsiZ(0), myX4Py1324JpsiZ(0), myX4Pz1324JpsiZ(0), myX4M1324JpsiZ(0),
    my4muVtxCL1423JpsiZ(0),myX5Px1423JpsiZ(0), myX5Py1423JpsiZ(0), myX5Pz1423JpsiZ(0), myX5M1423JpsiZ(0),
    myX6Px1423JpsiZ(0), myX6Py1423JpsiZ(0), myX6Pz1423JpsiZ(0), myX6M1423JpsiZ(0)
    //end by hwen
	//Jingqing Zhang added end
{
	//get token here for four-muon;
	gtRecordToken_ = consumes<L1GlobalTriggerReadoutRecord>(edm::InputTag("gtDigis"));
	gtbeamspotToken_ = consumes<BeamSpot>(edm::InputTag("offlineBeamSpot"));
	gtprimaryVtxToken_ = consumes<VertexCollection>(edm::InputTag("offlineSlimmedPrimaryVertices"));
	gtpatmuonToken_ = consumes<edm::View<pat::Muon> >(edm::InputTag("slimmedMuons"));
	gttriggerToken_ = consumes<edm::TriggerResults>(edm::InputTag("TriggerResults::HLT"));

	genParticlesToken_ = consumes<reco::GenParticleCollection>(edm::InputTag("genParticles"));
}


MultiLepPAT::~MultiLepPAT() {
	// do anything here that needs to be done at desctruction time
	// (e.g. close files, deallocate resources etc.)

}
// member functions

//    ofstream myfile("comparison.txt");
// ------------ method called to for each event  ------------
void MultiLepPAT::analyze(const edm::Event & iEvent, const edm::EventSetup & iSetup) {
	//PDG 2020
	const double myJmass=3.0969, myJmasserr=0.00004;
	const double myYmass=9.4603, myYmasserr=0.00005;
	const double mypsi2smass=3.686097, mypsi2smasserr=0.00003;
	const double myMumass = 0.1056583745;
	const double myMumasserr = myMumass * 1e-6;
	const double myPimass = 0.13957039;

    //PDG 2024
    const double myZmass=91.1880, myZmasserr=0.0020;


	if(doMC)
	{

		edm::Handle<reco::GenParticleCollection> genParticles;
		iEvent.getByToken(genParticlesToken_, genParticles);
		if (genParticles.isValid()) // xining MINIAOD
		{
			for (const auto& particle: *(genParticles.product())) {
				if( std::abs(particle.pdgId())  == 25  && particle.numberOfDaughters() ==2  )   
				{
					JHUMC_xPdgId->push_back( particle.pdgId() );
					JHUMC_xPx->push_back( particle.px() );
					JHUMC_xPy->push_back(  particle.py() );
					JHUMC_xPz->push_back(  particle.pz() );
					JHUMC_xM->push_back( particle.mass() );
					JHUMC_xChg->push_back( particle.charge() );
					nxJHUMC++;
					for (int myXdaui=0; myXdaui<2; myXdaui++) {
						if( myXdaui==0 ) 
						{
							JHUMCDau1PdgId->push_back( particle.daughter(myXdaui)->pdgId() );
						}
						if( myXdaui==1 ) 
						{
							JHUMCDau2PdgId->push_back( particle.daughter(myXdaui)->pdgId() );
						}
						for (int myXgranddaui=0; myXgranddaui<2; myXgranddaui++) {
							if(  myXdaui==0 ) 
							{
								JHUMC_Dau1muPx->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->px() );
								JHUMC_Dau1muPy->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->py() );
								JHUMC_Dau1muPz->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->pz() );
								JHUMC_Dau1muM->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->mass() );
								JHUMC_Dau1muChg->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->charge() );
								JHUMC_Dau1muPdgId->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->pdgId() );
							}
							if(  myXdaui==1 ) 
							{
								JHUMC_Dau2muPx->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->px() );
								JHUMC_Dau2muPy->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->py() );
								JHUMC_Dau2muPz->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->pz() );
								JHUMC_Dau2muM->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->mass() );
								JHUMC_Dau2muChg->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->charge() );
								JHUMC_Dau2muPdgId->push_back( particle.daughter(myXdaui)->daughter(myXgranddaui)->pdgId() );
							}
						}//	for (int myXgranddaui=0; myXgranddaui<2; myXgranddaui++) 				
					}//for (int myXdaui=0; myXdaui<2; myXdaui++)
				}// if( std::abs(particle.pdgId())  == 25  && particle.numberOfDaughters() ==2  )   
			}//for (const auto& particle: *(genParticles.product())) 
		}
	}

	//if doMC



	// get event content information

	using std::vector;
	using namespace edm;
	using namespace reco;
	using namespace std;

	runNum = iEvent.id().run();
	evtNum = iEvent.id().event();
	lumiNum = iEvent.id().luminosityBlock();

    const MagneticField &bFieldHandle = iSetup.getData(magneticFieldToken_);
    
    // first get HLT results
    edm::Handle < edm::TriggerResults > hltresults;
    try {
        iEvent.getByToken(gttriggerToken_, hltresults);
    }
    catch(...) {
        cout << "Couldn't get handle on HLT Trigger!" << endl;
    }
    if (!hltresults.isValid()) {
        cout << "No Trigger Results!" << endl;
    } else {
        int ntrigs = hltresults->size();
        if (ntrigs == 0) {
            cout << "No trigger name given in TriggerResults of the input " << endl;
        }

        // get hold of trigger names - based on TriggerResults object!
        edm::TriggerNames triggerNames_;
        triggerNames_ = iEvent.triggerNames(*hltresults);

        //      int nUpstrigger = TriggersForUpsilon_.size();
        int nJpsitrigger = TriggersForJpsi_.size();
        int nZtrigger    = TriggersForZ_.size();   

        for (int JpsiTrig = 0; JpsiTrig < nJpsitrigger; JpsiTrig++) {
            JpsiMatchTrig[JpsiTrig] = 0;
        }//jpsi trigger


        for (int ZTrig = 0; ZTrig < nZtrigger; ZTrig++) {   
            ZMatchTrig[ZTrig] = 0;
        }//Z trigger

        for (int itrig = 0; itrig < ntrigs; itrig++) {
            string trigName = triggerNames_.triggerName(itrig);
            int hltflag = (*hltresults)[itrig].accept();

            bool matched = false;

            for (unsigned int JpsiTrig = 0; JpsiTrig < TriggersForJpsi_.size(); JpsiTrig++) {
                //if (TriggersForJpsi_[JpsiTrig] == triggerNames_.triggerName(itrig)) {
                if (triggerNames_.triggerName(itrig).find(TriggersForJpsi_[JpsiTrig]) != string::npos) {
                    JpsiMatchTrig[JpsiTrig] = hltflag;
                    matched = true;
                    break;
                }

            }//Jpsi Trigger


            //added by hwen  
            for (unsigned int ZTrig = 0; ZTrig < TriggersForZ_.size(); ZTrig++) {
                if (triggerNames_.triggerName(itrig).find(TriggersForZ_[ZTrig]) != string::npos) {
                    ZMatchTrig[ZTrig] = hltflag;
                    matched = true;
                    break;
                }
            }//Z Trigger

            if (matched) {
                trigRes->push_back(hltflag);
                trigNames->push_back(trigName);
            }

            }

            for (int MatchTrig = 0; MatchTrig < nJpsitrigger; MatchTrig++) {
                MatchTriggerNames->push_back(TriggersForJpsi_[MatchTrig]);
            }

            for (int MatchTrig = 0; MatchTrig < nZtrigger; MatchTrig++) {   
                MatchTriggerNames->push_back(TriggersForZ_[MatchTrig]);
            }

            } // end of HLT trigger info

            edm::ESHandle<TransientTrackBuilder> theB = iSetup.getHandle(theTTBuilderToken_);

            Vertex thePrimaryV;
            Vertex theRecoVtx;
            Vertex theBeamSpotV;
            BeamSpot beamSpot;
            math::XYZPoint RefVtx;

			// get BeamSplot
			edm::Handle < reco::BeamSpot > beamSpotHandle;
			iEvent.getByToken(gtbeamspotToken_, beamSpotHandle);
			if (beamSpotHandle.isValid()) {
				beamSpot = *beamSpotHandle;
				theBeamSpotV = Vertex(beamSpot.position(), beamSpot.covariance3D());
			} else cout << "No beam spot available from EventSetup" << endl;


			Handle < VertexCollection > recVtxs;
			iEvent.getByToken(gtprimaryVtxToken_, recVtxs);
			//iEvent.getByLabel(vtxSample, recVtxs);
			unsigned int nVtxTrks = 0;


			///////////////////////////////////////////////////////////////////////
			////////////////Check Lines below for Primary Vertex///////////////////
			///////////////////////////////////////////////////////////////////////

			int mynGoodPrimVtx=0;
			//int mygoodprimvtxz[100];
			for(unsigned myi=0;myi<recVtxs->size();myi++) {
				if( (*recVtxs)[myi].ndof()>=5
						&& fabs((*recVtxs)[myi].z())<=24
						&& fabs( (*recVtxs)[myi].position().rho())<=2.0
				  ) {
					mynGoodPrimVtx++;
				}//if( (*vertices_h)[myi].ndof()>=5
			}
			nGoodPrimVtx = mynGoodPrimVtx;

			///////////////////////////////////////////////////////////////////////
			///////////////////////////////////////////////////////////////////////

			if (recVtxs->begin() != recVtxs->end()) {
				if (addXlessPrimaryVertex_ || resolveAmbiguity_) {
					thePrimaryV = Vertex(*(recVtxs->begin()));
				} else {
					for (reco::VertexCollection::const_iterator vtx = recVtxs->begin(); vtx != recVtxs->end(); ++vtx) {
						if (nVtxTrks < vtx->tracksSize()) {
							nVtxTrks = vtx->tracksSize();
							thePrimaryV = Vertex(*vtx);
						}
					}
				}
			} else {
				thePrimaryV = Vertex(beamSpot.position(), beamSpot.covariance3D());
			}

			RefVtx = thePrimaryV.position();
			priVtxX = (thePrimaryV.position().x());
			priVtxY = (thePrimaryV.position().y());
			priVtxZ = (thePrimaryV.position().z());
			priVtxXE = (thePrimaryV.xError());
			priVtxYE = (thePrimaryV.yError());
			priVtxZE = (thePrimaryV.zError());
			priVtxChiNorm = (thePrimaryV.normalizedChi2());
			priVtxChi = thePrimaryV.chi2();
			priVtxCL = ChiSquaredProbability((double) (thePrimaryV.chi2()), (double) (thePrimaryV.ndof()));


			// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
			// try reconstruction without fitting modules
			// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

			edm::Handle < edm::View < pat::Muon > > thePATMuonHandle;
			iEvent.getByToken(gtpatmuonToken_, thePATMuonHandle );


			if ( thePATMuonHandle->size()<2 ) return;

			if ( thePATMuonHandle->size()>=2 ) {

				//added by zhenhu for MuonID
				vector<std::string> theInputVariables;
				theInputVariables.push_back("validFrac");
				theInputVariables.push_back("globalChi2");
				theInputVariables.push_back("pt");
				theInputVariables.push_back("eta");
				theInputVariables.push_back("segComp");
				theInputVariables.push_back("chi2LocMom");
				theInputVariables.push_back("chi2LocPos");
				theInputVariables.push_back("glbTrackProb");
				theInputVariables.push_back("NTrkVHits");
				theInputVariables.push_back("NTrkEHitsOut");
				ReadBDT muonID(theInputVariables);
				vector<double> inputValues;
				inputValues.resize(10, 0.);

				//fill muon track block
				for (edm::View<pat::Muon>::const_iterator iMuonP = thePATMuonHandle->begin();
						iMuonP != thePATMuonHandle->end(); ++iMuonP) {
					// push back all muon information
					++nMu;

					//test Stoyan's pull distribution

					muIsPatLooseMuon->push_back( iMuonP->isLooseMuon()  );
					muIsPatTightMuon->push_back( iMuonP->isTightMuon(thePrimaryV) );
					muIsPatSoftMuon->push_back( iMuonP->isSoftMuon(thePrimaryV) );
					muIsPatMediumMuon->push_back( iMuonP->isMediumMuon()  );

					int muIsPatHybridMuonTemp = 0;

					if(
							iMuonP->isGlobalMuon() 
							&& iMuonP->isTrackerMuon()
							&& iMuonP->track()->hitPattern().trackerLayersWithMeasurement()>5
							&& iMuonP->innerTrack()->hitPattern().pixelLayersWithMeasurement()>0
							&& fabs(iMuonP->innerTrack()->dxy(RefVtx))<0.3
							&& fabs(iMuonP->innerTrack()->dz(RefVtx)) <20.0
					  )
					{
						muIsPatHybridMuonTemp = 1;
					}
					muIsPatHybridMuon->push_back(muIsPatHybridMuonTemp);

					muPx->push_back(iMuonP->px());
					muPy->push_back(iMuonP->py());
					muPz->push_back(iMuonP->pz());
					muCharge->push_back(iMuonP->charge());

					//doing muon isolation here
					//find the closest primary vertex first
					if (!(iMuonP->track().isNull())){
						double  minDist = 99999.;
						reco::Vertex closestPV;
						for (reco::VertexCollection::const_iterator iVtx = recVtxs->begin(); iVtx != recVtxs->end(); ++iVtx) {
							reco::TransientTrack myTranMutrk (iMuonP->track(),  &(bFieldHandle) );
							pair<bool,Measurement1D> the3DIpPairX = IPTools::absoluteImpactParameter3D(myTranMutrk, Vertex(*iVtx));
							if( iVtx->ndof()>=5 && fabs(iVtx->z())<=24
									&& fabs(iVtx->position().rho())<=2.0
									&& the3DIpPairX.first && minDist > the3DIpPairX.second.value()){
								minDist = the3DIpPairX.second.value();
								//cout<<"minDist="<<minDist<<endl;
								closestPV = Vertex(*iVtx);
							}//if( iVtx->ndof()>=5 && fabs(iVtx->z())<=24
						}//for (reco::VertexCollection::const_iterator iVtx 
						float myextratrkptsum=0.0;
						float myextratrkptsumratio=0.0;
						for(reco::Vertex::trackRef_iterator tv = closestPV.tracks_begin(); tv!=closestPV.tracks_end(); tv++){
							//Cannot get into this loop!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
							const reco::Track & iextraTrk=*(tv->get());
							reco::TrackBase::TrackQuality myquality=(const reco::TrackBase::TrackQuality) 2;
							TLorentzVector mymup4, mytrkp4;
							mymup4.SetXYZM(iMuonP->track()->px(),iMuonP->track()->py(),iMuonP->track()->pz(), myMumass);
							mytrkp4.SetXYZM(iextraTrk.px(),iextraTrk.py(),iextraTrk.pz(), myPimass);
							if(iextraTrk.pt() > 0.9
									&& iextraTrk.quality(myquality)
									&& tv->key() != iMuonP->track().key()
									&& deltaR( mymup4.Eta(), mymup4.Phi(), mytrkp4.Eta(), mytrkp4.Phi() ) <0.3
							  ){
								//check if this track is a muon
								bool thetrkismuon=false;
								for (edm::View < pat::Muon >::const_iterator mymuon = thePATMuonHandle->begin();
										mymuon != thePATMuonHandle->end(); ++mymuon) {				
									const pat::Muon * mymuobj = dynamic_cast < const pat::Muon * >(mymuon->originalObject());
									if( (!(mymuobj->track().isNull()))  
											&& mymuobj->track().key()==tv->key()  
											//loose muon id
											&& muon::isGoodMuon(*mymuobj, muon::SelectionType(11))
											&& mymuobj->track()->hitPattern().trackerLayersWithMeasurement()>5
											&& mymuobj->innerTrack()->hitPattern().pixelLayersWithMeasurement()>1
											&& mymuobj->innerTrack()->normalizedChi2() <1.8
											&& fabs(mymuobj->innerTrack()->dxy(RefVtx))<3.0
											&& fabs(mymuobj->innerTrack()->dz(RefVtx)) <30.0
											//loose muon id end
									  )  
									{thetrkismuon=true; }
								}
								if( !thetrkismuon ) myextratrkptsum+=iextraTrk.pt();
							}
						}// for(reco::Vertex::trackRef_iterator tv
						myextratrkptsumratio=myextratrkptsum/iMuonP->track()->pt();
					muIsoratio->push_back( myextratrkptsumratio );
				} else {
					muIsoratio->push_back( -1. );
				}
				//end doing muon isolation here

					float mymuMVABs=-1;

					bool JpsiTrigger = false;

					for (unsigned int JpsiTrig = 0; JpsiTrig < TriggersForJpsi_.size(); JpsiTrig++) {
						if (JpsiMatchTrig[JpsiTrig] != 0) {

							pat::TriggerObjectStandAloneCollection muJpsiHLTMatches;

							for(unsigned int muObj = 0; muObj<iMuonP->triggerObjectMatches().size(); muObj++)
							{
								pat::TriggerObjectStandAlone* Obj = (pat::TriggerObjectStandAlone*) iMuonP->triggerObjectMatch(muObj);
								if(Obj != 0)
								{
									Obj->unpackFilterLabels(iEvent,*hltresults);
									if (Obj->hasFilterLabel(FiltersForJpsi_[JpsiTrig])) muJpsiHLTMatches.push_back(*Obj);;
								}
							}
							bool pass1 = muJpsiHLTMatches.size() > 0;
							if(pass1) JpsiTrigger = true;
						}
					}


					muIsJpsiTrigMatch->push_back(JpsiTrigger);


					//added by hwen
					bool ZTrigger = false;

                                        for (unsigned int ZTrig = 0; ZTrig < TriggersForZ_.size(); ZTrig++) {
                                                if (ZMatchTrig[ZTrig] != 0) {

                                                        pat::TriggerObjectStandAloneCollection muZHLTMatches;

                                                        for(unsigned int muObj = 0; muObj<iMuonP->triggerObjectMatches().size(); muObj++)
                                                        {
                                                                pat::TriggerObjectStandAlone* Obj = (pat::TriggerObjectStandAlone*) iMuonP->triggerObjectMatch(muObj);
                                                                if(Obj != 0)
                                                                {
                                                                        Obj->unpackFilterLabels(iEvent,*hltresults);
                                                                        if (Obj->hasFilterLabel(FiltersForZ_[ZTrig])) muZHLTMatches.push_back(*Obj);;
                                                                }
                                                        }
                                                        bool pass1 = muZHLTMatches.size() > 0;
                                                        if(pass1) ZTrigger = true;
                                                }
                                        }

				muIsZTrigMatch->push_back(ZTrigger);

				muD0->push_back(-999.f);    muD0E->push_back(-999.f);    muDz->push_back(-999.f);
				muChi2->push_back(-9.f);    muGlChi2->push_back(-9.f);   mufHits->push_back(-9.f);
				muNDF->push_back(-9);       muGlNDF->push_back(-9);
				muPhits->push_back(-9);     muShits->push_back(-9);      muGlMuHits->push_back(-9);
				muType->push_back(-9);      muQual->push_back(-9);       muTrack->push_back(-9);
				muFirstBarrel->push_back(false); muFirstEndCap->push_back(false);
				muDzVtx->push_back(-999.f); muDxyVtx->push_back(-999.f);
				muMVAMuonID->push_back(-9.f); musegmentCompatibility->push_back(-9.f);
				muUpsVrtxMatch->push_back(-9); muL3TriggerMatch->push_back(-9);

				munMatchedSeg->push_back(iMuonP->numberOfMatches(reco::Muon::SegmentArbitration));

				}
			}

			//fill muon track block end

			int numSoftMuons = 0;   
			int numTightMuons = 0;
			bool hwencut = false;	
			float cut_4muvtx = 0.0008;
			unsigned int dbgMuon1Pass = 0, dbgMuon2Pass = 0, dbgMuon3Pass = 0, dbgMuon4Pass = 0;
			unsigned int dbgMuonNullTrack = 0, dbgMuonPtFail = 0, dbgMuonChiFail = 0;
			unsigned int dbgMuonDxyFail = 0, dbgMuonDzFail = 0, dbgMuonPixFail = 0;
			unsigned int dbgMuonStripFail = 0, dbgMuonTypeFail = 0;
			unsigned int dbgFourMuRawComb = 0, dbgFourMuChargePass = 0;
			unsigned int dbgFourMuVtxFitTried = 0, dbgFourMuVtxFitValid = 0;
			unsigned int dbgFourMuVtxFitInvalid = 0;
			unsigned int dbgFourMuAdaptiveVtxFitTried = 0, dbgFourMuAdaptiveVtxFitValid = 0;
			unsigned int dbgFourMuAdaptiveVtxFitInvalid = 0, dbgFourMuAdaptiveVtxFitException = 0;
			unsigned int dbgFourMuStored = 0;


		// Use the CMS standard soft muon ID for the MinNumSoft event gate.
		// muIsPatHybridMuon is still stored in the ntuple only as a diagnostic branch.
		if (muIsPatSoftMuon->size() >=2){
			for (unsigned int i = 0; i < muIsPatSoftMuon->size(); i++){
				if ((*muIsPatSoftMuon)[i] == 1){
					numSoftMuons++;
				}
			}
		}
			if (muIsPatTightMuon->size() >=2){
                                for (unsigned int i = 0; i < muIsPatTightMuon->size(); i++){
                                        if ((*muIsPatTightMuon)[i] == 1){
                                                numTightMuons++;
                                        }
                                }
                        }

			const bool passPatMuon2 = thePATMuonHandle->size() >= 2;
			const bool passPatMuon4 = thePATMuonHandle->size() >= 4;
			const bool passSoftReq = numSoftMuons >= nSoft_c;
			const bool passTightReq = numTightMuons >= nTight_c;
			const bool passEventGate = passPatMuon2 && passSoftReq && passTightReq;

			++gFourMuCutFlow.eventsAll;
			if (passPatMuon2) ++gFourMuCutFlow.eventsPatMuon2;
			if (passPatMuon4) ++gFourMuCutFlow.eventsPatMuon4;
			if (passPatMuon2 && passSoftReq) ++gFourMuCutFlow.eventsSoft;
			if (passPatMuon2 && passSoftReq && passTightReq) ++gFourMuCutFlow.eventsTight;
			if (passEventGate) ++gFourMuCutFlow.eventsGate;

			//added by hwen for 4mu vtx cut
			//bool min4muvtx;


			//get the four moun fit, but first also fit dimuon
			//readme #1: to reduce the size of the ntuple, we set the minimum number of Softmuons to be 4, 
			//         so that the mumuonly block will be unuseful. 
			//      if you want to use the mumuonly block, set the minimum number of Softmuons to be 2 or remove it.
			if ( /*thePATTrackHandle->size()>=2 &&*/ passEventGate) {
				// get X and MyFourMuon cands
				for (edm::View < pat::Muon >::const_iterator iMuon1 = thePATMuonHandle->begin();
						iMuon1 != thePATMuonHandle->end(); ++iMuon1) {

					// check for mu1
					TrackRef muTrack1 = iMuon1->track();
					if (muTrack1.isNull()) {
						++dbgMuonNullTrack;
						continue;
					}

				reco::Track recoMu1 = *iMuon1->track();
				if (recoMu1.pt() < MuPt_c) { ++dbgMuonPtFail; continue; }
				if (recoMu1.chi2()/recoMu1.ndof() > MuNormChi_c) { ++dbgMuonChiFail; continue; }
				if (fabs(recoMu1.dxy(RefVtx)) > MuDxy_c) { ++dbgMuonDxyFail; continue; }
				if (fabs(recoMu1.dz(RefVtx)) > MuDz_c) { ++dbgMuonDzFail; continue; }
				if (recoMu1.hitPattern().numberOfValidPixelHits() < MuPixHits_c) { ++dbgMuonPixFail; continue; }
				if (recoMu1.hitPattern().numberOfValidStripHits() < MuSiHits_c) { ++dbgMuonStripFail; continue; }
				if (!iMuon1->isTrackerMuon() && !iMuon1->isGlobalMuon()) { ++dbgMuonTypeFail; continue; }
				++dbgMuon1Pass;
					// next check for mu2
					for (edm::View < pat::Muon >::const_iterator iMuon2 = iMuon1 + 1;
							iMuon2 != thePATMuonHandle->end(); ++iMuon2) {
						TrackRef muTrack2 = iMuon2->track();
						if (muTrack2.isNull()) {
							++dbgMuonNullTrack;
							continue;
						}

					reco::Track recoMu2 = *iMuon2->track();	   
					if (recoMu2.pt() < MuPt_c) { ++dbgMuonPtFail; continue; }
					if (recoMu2.chi2()/recoMu2.ndof() > MuNormChi_c) { ++dbgMuonChiFail; continue; }
					if (fabs(recoMu2.dxy(RefVtx)) > MuDxy_c) { ++dbgMuonDxyFail; continue; }
					if (fabs(recoMu2.dz(RefVtx)) > MuDz_c) { ++dbgMuonDzFail; continue; }
					if (recoMu2.hitPattern().numberOfValidPixelHits() < MuPixHits_c) { ++dbgMuonPixFail; continue; }
					if (recoMu2.hitPattern().numberOfValidStripHits() < MuSiHits_c) { ++dbgMuonStripFail; continue; }
					if (!iMuon2->isTrackerMuon() && !iMuon2->isGlobalMuon()) { ++dbgMuonTypeFail; continue; }
					++dbgMuon2Pass;
						//added by yik for mumuonly block
						//requested by ARC to remove charge requirement

						if ( /*thePATTrackHandle->size()>=4 &&*/ thePATMuonHandle->size()>=4 ) {
							// next check for mu3
							for (edm::View < pat::Muon >::const_iterator iMuon3 = iMuon2 + 1;
									iMuon3 != thePATMuonHandle->end(); ++iMuon3) { 
								TrackRef muTrack3 = iMuon3->track();
								if (muTrack3.isNull()) {
									++dbgMuonNullTrack;
									continue;
								}

							reco::Track recoMu3 = *iMuon3->track();
							if (recoMu3.pt() < MuPt_c) { ++dbgMuonPtFail; continue; }
							if (recoMu3.chi2()/recoMu3.ndof() > MuNormChi_c) { ++dbgMuonChiFail; continue; }
							if (fabs(recoMu3.dxy(RefVtx)) > MuDxy_c) { ++dbgMuonDxyFail; continue; }
							if (fabs(recoMu3.dz(RefVtx)) > MuDz_c) { ++dbgMuonDzFail; continue; }
							if (recoMu3.hitPattern().numberOfValidPixelHits() < MuPixHits_c) { ++dbgMuonPixFail; continue; }
							if (recoMu3.hitPattern().numberOfValidStripHits() < MuSiHits_c) { ++dbgMuonStripFail; continue; }
							if (!iMuon3->isTrackerMuon() && !iMuon3->isGlobalMuon()) { ++dbgMuonTypeFail; continue; }
							++dbgMuon3Pass;
								// next check for mu4
								for (edm::View < pat::Muon >::const_iterator iMuon4 = iMuon3 + 1;
										iMuon4 != thePATMuonHandle->end(); ++iMuon4) { 
									TrackRef muTrack4 = iMuon4->track();
									if (muTrack4.isNull()) {
										++dbgMuonNullTrack;
										continue;
									}

								reco::Track recoMu4 = *iMuon4->track();
								if (recoMu4.pt() < MuPt_c) { ++dbgMuonPtFail; continue; }
								if (recoMu4.chi2()/recoMu4.ndof() > MuNormChi_c) { ++dbgMuonChiFail; continue; }
								if (fabs(recoMu4.dxy(RefVtx)) > MuDxy_c) { ++dbgMuonDxyFail; continue; }
								if (fabs(recoMu4.dz(RefVtx)) > MuDz_c) { ++dbgMuonDzFail; continue; }
								if (recoMu4.hitPattern().numberOfValidPixelHits() < MuPixHits_c) { ++dbgMuonPixFail; continue; }
								if (recoMu4.hitPattern().numberOfValidStripHits() < MuSiHits_c) { ++dbgMuonStripFail; continue; }
								if (!iMuon4->isTrackerMuon() && !iMuon4->isGlobalMuon()) { ++dbgMuonTypeFail; continue; }
								++dbgMuon4Pass;
								++dbgFourMuRawComb;
									//check that the charge of the four muons to be zero
									//requested by ARC to remove charge requirement

									if ( (iMuon1->charge()+iMuon2->charge()+iMuon3->charge()+iMuon4->charge() ) != 0 )  continue;  //to reduce storage space, kee this cut;  to see same charg control smaple, comment it.
									++dbgFourMuChargePass;


									// Get The four-muon information 
									TransientTrack muon1TT(muTrack1, &(bFieldHandle));
									TransientTrack muon2TT(muTrack2, &(bFieldHandle));
									TransientTrack muon3TT(muTrack3, &(bFieldHandle));
									TransientTrack muon4TT(muTrack4, &(bFieldHandle));


									KinematicParticleFactoryFromTransientTrack pFactory;

									// The mass of a muon and the insignificant mass sigma 
									// to avoid singularities in the covariance matrix.
									ParticleMass muon_mass = myMumass;    // pdg mass
									float muon_sigma = myMumasserr;

									// initial chi2 and ndf before kinematic fits.
									float chi = 0.;
									float ndf = 0.;
									vector < RefCountedKinematicParticle > muonParticles;
									muonParticles.push_back(pFactory.particle(muon1TT, muon_mass, chi, ndf, muon_sigma));
									muonParticles.push_back(pFactory.particle(muon2TT, muon_mass, chi, ndf, muon_sigma));
									muonParticles.push_back(pFactory.particle(muon3TT, muon_mass, chi, ndf, muon_sigma));
									muonParticles.push_back(pFactory.particle(muon4TT, muon_mass, chi, ndf, muon_sigma));

									KinematicParticleVertexFitter fitter;
									RefCountedKinematicTree myFourMuonVertexFitTree;
									++dbgFourMuVtxFitTried;
									myFourMuonVertexFitTree = fitter.fit(muonParticles);

									if (!myFourMuonVertexFitTree->isValid()) {
										++dbgFourMuVtxFitInvalid;

										std::vector<TransientTrack> fourMuonTransientTracks;
										fourMuonTransientTracks.push_back(muon1TT);
										fourMuonTransientTracks.push_back(muon2TT);
										fourMuonTransientTracks.push_back(muon3TT);
										fourMuonTransientTracks.push_back(muon4TT);

										bool adaptiveVtxValid = false;
										++dbgFourMuAdaptiveVtxFitTried;
										try {
											AdaptiveVertexFitter adaptiveVtxFitter;
											TransientVertex adaptiveVtx = adaptiveVtxFitter.vertex(fourMuonTransientTracks);
											adaptiveVtxValid = adaptiveVtx.isValid();
											if (adaptiveVtxValid) {
												++dbgFourMuAdaptiveVtxFitValid;
											} else {
												++dbgFourMuAdaptiveVtxFitInvalid;
											}
										} catch (...) {
											++dbgFourMuAdaptiveVtxFitException;
										}

										if ((Debug_ || gFourMuCutFlow.fourMuFailedDebugPrinted < 20) &&
												gFourMuCutFlow.fourMuFailedDebugPrinted < 20) {
											++gFourMuCutFlow.fourMuFailedDebugPrinted;
											std::cout << "[MultiLepPAT 4mu vtx debug] run=" << runNum
											          << " lumi=" << lumiNum
											          << " event=" << evtNum
											          << " idx=" << std::distance(thePATMuonHandle->begin(), iMuon1)
											          << "," << std::distance(thePATMuonHandle->begin(), iMuon2)
											          << "," << std::distance(thePATMuonHandle->begin(), iMuon3)
											          << "," << std::distance(thePATMuonHandle->begin(), iMuon4)
											          << " charge=" << iMuon1->charge() << ","
											          << iMuon2->charge() << "," << iMuon3->charge()
											          << "," << iMuon4->charge()
											          << " soft=" << iMuon1->isSoftMuon(thePrimaryV) << ","
											          << iMuon2->isSoftMuon(thePrimaryV) << ","
											          << iMuon3->isSoftMuon(thePrimaryV) << ","
											          << iMuon4->isSoftMuon(thePrimaryV)
											          << " tight=" << iMuon1->isTightMuon(thePrimaryV) << ","
											          << iMuon2->isTightMuon(thePrimaryV) << ","
											          << iMuon3->isTightMuon(thePrimaryV) << ","
											          << iMuon4->isTightMuon(thePrimaryV)
											          << " adaptiveValid=" << adaptiveVtxValid
											          << std::endl;

											std::cout << "  mu1 pt/eta/dxy/dz/chi2ndof/pix/strip/layers/trk/glb="
											          << recoMu1.pt() << "/" << recoMu1.eta() << "/"
											          << recoMu1.dxy(RefVtx) << "/" << recoMu1.dz(RefVtx)
											          << "/" << recoMu1.normalizedChi2() << "/"
											          << recoMu1.hitPattern().numberOfValidPixelHits() << "/"
											          << recoMu1.hitPattern().numberOfValidStripHits() << "/"
											          << recoMu1.hitPattern().trackerLayersWithMeasurement()
											          << "/" << iMuon1->isTrackerMuon()
											          << "/" << iMuon1->isGlobalMuon() << std::endl;
											std::cout << "  mu2 pt/eta/dxy/dz/chi2ndof/pix/strip/layers/trk/glb="
											          << recoMu2.pt() << "/" << recoMu2.eta() << "/"
											          << recoMu2.dxy(RefVtx) << "/" << recoMu2.dz(RefVtx)
											          << "/" << recoMu2.normalizedChi2() << "/"
											          << recoMu2.hitPattern().numberOfValidPixelHits() << "/"
											          << recoMu2.hitPattern().numberOfValidStripHits() << "/"
											          << recoMu2.hitPattern().trackerLayersWithMeasurement()
											          << "/" << iMuon2->isTrackerMuon()
											          << "/" << iMuon2->isGlobalMuon() << std::endl;
											std::cout << "  mu3 pt/eta/dxy/dz/chi2ndof/pix/strip/layers/trk/glb="
											          << recoMu3.pt() << "/" << recoMu3.eta() << "/"
											          << recoMu3.dxy(RefVtx) << "/" << recoMu3.dz(RefVtx)
											          << "/" << recoMu3.normalizedChi2() << "/"
											          << recoMu3.hitPattern().numberOfValidPixelHits() << "/"
											          << recoMu3.hitPattern().numberOfValidStripHits() << "/"
											          << recoMu3.hitPattern().trackerLayersWithMeasurement()
											          << "/" << iMuon3->isTrackerMuon()
											          << "/" << iMuon3->isGlobalMuon() << std::endl;
											std::cout << "  mu4 pt/eta/dxy/dz/chi2ndof/pix/strip/layers/trk/glb="
											          << recoMu4.pt() << "/" << recoMu4.eta() << "/"
											          << recoMu4.dxy(RefVtx) << "/" << recoMu4.dz(RefVtx)
											          << "/" << recoMu4.normalizedChi2() << "/"
											          << recoMu4.hitPattern().numberOfValidPixelHits() << "/"
											          << recoMu4.hitPattern().numberOfValidStripHits() << "/"
											          << recoMu4.hitPattern().trackerLayersWithMeasurement()
											          << "/" << iMuon4->isTrackerMuon()
											          << "/" << iMuon4->isGlobalMuon() << std::endl;
										}
									}



									/////// assign tmp values/////
									double MyFourMuonrVtxMag2DD = -999., MyFourMuonsigmaRvtxMag2DDtmp = -999.;
									float cosAlphatmp = -9, MyFourMuonFLSigtmp = -999;

									float myFourMuontmp = -9., myFourMuontmpErr = -9., myFourMuonVtxXtmp = -999., myFourMuonVtxYtmp = -999., myFourMuonVtxZtmp = -999., myFourMuonVtxXEtmp = -9., myFourMuonVtxYEtmp = -9., myFourMuonVtxZEtmp = -9.,myFourMuonVtxCLtmp = -999., myFourMuonVtxCL2tmp = -999., myFourMuonPxtmp = -999., myFourMuonPytmp = -999, myFourMuonPztmp = -999., tmpCTauFourMuon =-999, tmpCTauErrFourMuon =-9;

									int myMu4NDFtmp = -99, myMu3NDFtmp = -99, myMu2NDFtmp = -99, myMu1NDFtmp = -99, 
										myHitBeforetmp = -9,myMissAftertmp=-9;
									float myMu4Pxtmp = -999., myMu4Pytmp = -999.,myMu4Pztmp = -999., myMu4Chi2tmp = -999., myMu3Pxtmp = -999., myMu3Pytmp = -999., myMu3Pztmp = -999., myMu3Chi2tmp = -999., myMu2Pxtmp = -999.,  myMu2Pytmp = -999., myMu2Pztmp = -999., myMu2Chi2tmp = -999., myMu1Pxtmp = -999., myMu1Pytmp = -999., myMu1Pztmp =-999., myMu1Chi2tmp = -999.;

									double myTrkIsoOverFourMuSumpttmp = 0.0,  myTrkIsoOverFourMuVectpttmp= 0.0;




									if (myFourMuonVertexFitTree->isValid()) {
										++dbgFourMuVtxFitValid;
										myFourMuonVertexFitTree->movePointerToTheTop();

										///Get hit pattern of tracks after and before vrtx Reco.///
										vector<reco::Track> tmptracks;
										tmptracks.push_back(recoMu1);
										tmptracks.push_back(recoMu2);
										tmptracks.push_back(recoMu3);
										tmptracks.push_back(recoMu4);
										myHitBeforetmp = GetHitsBefore(iSetup,tmptracks,myFourMuonVertexFitTree);
										myMissAftertmp = GetMissesAfter(iSetup,tmptracks,myFourMuonVertexFitTree);

										RefCountedKinematicParticle myFourMuon_vFit_noMC = myFourMuonVertexFitTree->currentParticle();
										RefCountedKinematicVertex myFourMuon_vFit_vertex_noMC = myFourMuonVertexFitTree->currentDecayVertex();
										myFourMuontmp=myFourMuon_vFit_noMC->currentState().mass();
										if(myFourMuon_vFit_noMC->currentState().kinematicParametersError().matrix()(6,6)>=0.0 ) {
											myFourMuontmpErr=sqrt(myFourMuon_vFit_noMC->currentState().kinematicParametersError().matrix()(6,6));
										}


										tmpCTauFourMuon = GetcTau(myFourMuon_vFit_vertex_noMC,myFourMuon_vFit_noMC,theBeamSpotV);
										tmpCTauErrFourMuon = GetcTauErr(myFourMuon_vFit_vertex_noMC,myFourMuon_vFit_noMC,theBeamSpotV);

										// added by asli
										std::vector<double> MyFourMuonVtxEVec;
										MyFourMuonVtxEVec.push_back( myFourMuon_vFit_vertex_noMC->error().cxx() );
										MyFourMuonVtxEVec.push_back( myFourMuon_vFit_vertex_noMC->error().cyx() );
										MyFourMuonVtxEVec.push_back( myFourMuon_vFit_vertex_noMC->error().cyy() );
										MyFourMuonVtxEVec.push_back( myFourMuon_vFit_vertex_noMC->error().czx() );
										MyFourMuonVtxEVec.push_back( myFourMuon_vFit_vertex_noMC->error().czy() );
										MyFourMuonVtxEVec.push_back( myFourMuon_vFit_vertex_noMC->error().czz() );

										SMatrixSym3D MyFourMuonVtxCov(MyFourMuonVtxEVec.begin(), MyFourMuonVtxEVec.end());
										SMatrixSym3D totalCovMyFourMuon = MyFourMuonVtxCov + beamSpot.covariance3D();
										SVector3 MyFourMuondistanceVector2DD( myFourMuon_vFit_vertex_noMC->position().x() - beamSpot.x0(), myFourMuon_vFit_vertex_noMC->position().y() - beamSpot.y0(), 0. );

										MyFourMuonrVtxMag2DD = ROOT::Math::Mag(MyFourMuondistanceVector2DD);

										MyFourMuonsigmaRvtxMag2DDtmp = sqrt(ROOT::Math::Similarity(totalCovMyFourMuon, MyFourMuondistanceVector2DD)) / MyFourMuonrVtxMag2DD;

										MyFourMuonFLSigtmp = (MyFourMuonrVtxMag2DD/MyFourMuonsigmaRvtxMag2DDtmp);
										// finish added by asli

										myFourMuonVertexFitTree->movePointerToTheFirstChild();
										RefCountedKinematicParticle mu1CandMC = myFourMuonVertexFitTree->currentParticle();
										myFourMuonVertexFitTree->movePointerToTheNextChild();
										RefCountedKinematicParticle mu2CandMC = myFourMuonVertexFitTree->currentParticle();
										myFourMuonVertexFitTree->movePointerToTheNextChild();
										RefCountedKinematicParticle mu3CandMC = myFourMuonVertexFitTree->currentParticle();
										myFourMuonVertexFitTree->movePointerToTheNextChild();
										RefCountedKinematicParticle mu4CandMC = myFourMuonVertexFitTree->currentParticle();

										KinematicParameters myFourMuonMu1KP = mu1CandMC->currentState().kinematicParameters();
										KinematicParameters myFourMuonMu2KP = mu2CandMC->currentState().kinematicParameters();
										KinematicParameters myFourMuonMu3KP = mu3CandMC->currentState().kinematicParameters();
										KinematicParameters myFourMuonMu4KP = mu4CandMC->currentState().kinematicParameters();

										// added by asli
										math::XYZVector pperp(myFourMuonMu4KP.momentum().x() + myFourMuonMu3KP.momentum().x() + myFourMuonMu2KP.momentum().x() + myFourMuonMu1KP.momentum().x(),
												myFourMuonMu4KP.momentum().y() + myFourMuonMu3KP.momentum().y() + myFourMuonMu2KP.momentum().y() + myFourMuonMu1KP.momentum().y(),
												0.);

										//vertex direction
										GlobalPoint displacementFromBeamspot( -1*((beamSpot.x0() - myFourMuon_vFit_vertex_noMC->position().x()) +(myFourMuon_vFit_vertex_noMC->position().z() - beamSpot.z0()) * beamSpot.dxdz()),
												-1*((beamSpot.y0() - myFourMuon_vFit_vertex_noMC->position().y()) +(myFourMuon_vFit_vertex_noMC->position().z() - beamSpot.z0()) * beamSpot.dydz()),
												0);

										Vertex::Point vperp(displacementFromBeamspot.x(),displacementFromBeamspot.y(),0.);
										cosAlphatmp = vperp.Dot(pperp)/(vperp.R()*pperp.R());

										//////////////Fill tmp variables ///////////////
										myFourMuonVtxXtmp = myFourMuon_vFit_vertex_noMC->position().x();
										myFourMuonVtxYtmp = myFourMuon_vFit_vertex_noMC->position().y();
										myFourMuonVtxZtmp = myFourMuon_vFit_vertex_noMC->position().z();
										myFourMuonVtxXEtmp = sqrt(myFourMuon_vFit_vertex_noMC->error().cxx());
										myFourMuonVtxYEtmp = sqrt(myFourMuon_vFit_vertex_noMC->error().cyy());
										myFourMuonVtxZEtmp = sqrt(myFourMuon_vFit_vertex_noMC->error().czz());
										myFourMuonVtxCLtmp = ChiSquaredProbability((double) (myFourMuon_vFit_vertex_noMC->chiSquared()), (double) (myFourMuon_vFit_vertex_noMC->degreesOfFreedom()));
										myFourMuonVtxCL2tmp = myFourMuon_vFit_vertex_noMC->chiSquared();
										myFourMuonPxtmp = myFourMuonMu4KP.momentum().x() + myFourMuonMu3KP.momentum().x() + myFourMuonMu2KP.momentum().x() + myFourMuonMu1KP.momentum().x();
										myFourMuonPytmp = myFourMuonMu4KP.momentum().y() + myFourMuonMu3KP.momentum().y() + myFourMuonMu2KP.momentum().y() + myFourMuonMu1KP.momentum().y();
										myFourMuonPztmp = myFourMuonMu4KP.momentum().z() + myFourMuonMu3KP.momentum().z() + myFourMuonMu2KP.momentum().z() + myFourMuonMu1KP.momentum().z();

//										if (myFourMuonVtxCLtmp < cut_4muvtx) continue;	//added by hwen	
										myMu4Pxtmp = myFourMuonMu4KP.momentum().x();
										myMu4Pytmp = myFourMuonMu4KP.momentum().y();
										myMu4Pztmp = myFourMuonMu4KP.momentum().z();
										myMu4Chi2tmp = mu4CandMC->chiSquared();
										myMu4NDFtmp = mu4CandMC->degreesOfFreedom();

										myMu3Pxtmp = myFourMuonMu3KP.momentum().x();
										myMu3Pytmp = myFourMuonMu3KP.momentum().y();
										myMu3Pztmp = myFourMuonMu3KP.momentum().z();
										myMu3Chi2tmp = mu3CandMC->chiSquared();
										myMu3NDFtmp = mu3CandMC->degreesOfFreedom();

										myMu2Pxtmp = myFourMuonMu2KP.momentum().x();
										myMu2Pytmp = myFourMuonMu2KP.momentum().y();
										myMu2Pztmp = myFourMuonMu2KP.momentum().z();
										myMu2Chi2tmp = mu2CandMC->chiSquared();
										myMu2NDFtmp = mu2CandMC->degreesOfFreedom();

										myMu1Pxtmp = myFourMuonMu1KP.momentum().x();
										myMu1Pytmp = myFourMuonMu1KP.momentum().y();
										myMu1Pztmp = myFourMuonMu1KP.momentum().z();
										myMu1Chi2tmp = mu1CandMC->chiSquared();
										myMu1NDFtmp = mu1CandMC->degreesOfFreedom();

								}

								//if (!myFourMuonVertexFitTree->isValid()) continue;

									////////////////////////////////////////////////////////////////////////////////////////////////////////////
									////////////////////////Mass constraint fit starts here; by Maksat////////////////////////////////////////////
									////////////////////////////////////////////////////////////////////////////////////////////////////////////
									float myJpsi1massmasstmp=-9, myJpsi1massmasserrtmp=-1,myJpsi2massmasstmp=-9, myJpsi2massmasserrtmp=-1;
									float myJpsi3massmasstmp=-9, myJpsi3massmasserrtmp=-1,myJpsi4massmasstmp=-9, myJpsi4massmasserrtmp=-1;
									float myJpsi5massmasstmp=-9, myJpsi5massmasserrtmp=-1,myJpsi6massmasstmp=-9, myJpsi6massmasserrtmp=-1;

								double myJpsi1Jpsi2DisXYtmp=-9, myJpsi3Jpsi4DisXYtmp=-9, myJpsi5Jpsi6DisXYtmp=-9;
									double myJpsi1Jpsi2DisZtmp=-9, myJpsi3Jpsi4DisZtmp=-9, myJpsi5Jpsi6DisZtmp=-9;
									double tmpCTauJpsi1=-999,tmpCTauErrJpsi1=-9,tmpCTauJpsi2=-999,tmpCTauErrJpsi2=-9,tmpCTauJpsi3=-999,tmpCTauErrJpsi3=-9,tmpCTauJpsi4=-999,tmpCTauErrJpsi4=-9,tmpCTauJpsi5=-999,tmpCTauErrJpsi5=-9,tmpCTauJpsi6=-999,tmpCTauErrJpsi6=-9 ; 
									double tmpJpsi1ChiProb=-1, tmpJpsi2ChiProb=-1, tmpJpsi3ChiProb=-1,tmpJpsi4ChiProb=-1,
										   tmpJpsi5ChiProb=-1,tmpJpsi6ChiProb=-1;
									int tmpJpsi1hitVrtx=-9,tmpJpsi2hitVrtx=-9,tmpJpsi3hitVrtx=-9,tmpJpsi4hitVrtx=-9,tmpJpsi5hitVrtx=-9,
										tmpJpsi6hitVrtx=-9,tmpJpsi1missVrtx=-9,tmpJpsi2missVrtx=-9,tmpJpsi3missVrtx=-9,tmpJpsi4missVrtx=-9,tmpJpsi5missVrtx=-9,tmpJpsi6missVrtx=-9;

									vector<RefCountedKinematicParticle> muonP12, muonP34, muonP13, muonP24, muonP14, muonP23;
									vector<RefCountedKinematicParticle> Chi_1, Chi_2,  Chi_3;
									vector<reco::Track> trackJpsi1,trackJpsi2,trackJpsi3,trackJpsi4,trackJpsi5,trackJpsi6;

									/////creating the vertex fitter
									KinematicParticleVertexFitter kpvFitter;
									/////creating the particle fitter
									KinematicParticleFitter csFitter;

									//modified by yik  to be chekced by zhang
									ParticleMass jp1, jp2; 
									float jp_m_sigma1, jp_m_sigma2;
									KinematicConstraint * jpsi_c1;
									KinematicConstraint * jpsi_c2;

                                    float mymass1234JpsiZtmp=-9, myX1JpsiZChiProbtmp=-9, myX2JpsiZChiProbtmp=-9, mymass1324JpsiZtmp=-9, myX3JpsiZChiProbtmp=-9, myX4JpsiZChiProbtmp=-9, mymass1423JpsiZtmp=-9, myX5JpsiZChiProbtmp=-9, myX6JpsiZChiProbtmp=-9;

									//Jingqing Zhang added, modified by yik later, mainly changed the variable names
                                   
                                   //added by hwen
                                    float my4muVtxCL1234JpsiZTmp = -9, myX1Px1234JpsiZTmp = -9, myX1Py1234JpsiZTmp = -9, myX1Pz1234JpsiZTmp = -9, myX1M1234JpsiZTmp = -9, myX2Px1234JpsiZTmp = -9, myX2Py1234JpsiZTmp = -9, myX2Pz1234JpsiZTmp = -9, myX2M1234JpsiZTmp = -9, my4muVtxCL1324JpsiZTmp = -9, myX3Px1324JpsiZTmp = -9, myX3Py1324JpsiZTmp = -9, myX3Pz1324JpsiZTmp = -9, myX3M1324JpsiZTmp = -9, myX4Px1324JpsiZTmp = -9, myX4Py1324JpsiZTmp = -9, myX4Pz1324JpsiZTmp = -9, myX4M1324JpsiZTmp = -9, my4muVtxCL1423JpsiZTmp = -9, myX5Px1423JpsiZTmp = -9, myX5Py1423JpsiZTmp = -9, myX5Pz1423JpsiZTmp = -9, myX5M1423JpsiZTmp = -9, myX6Px1423JpsiZTmp = -9, myX6Py1423JpsiZTmp = -9, myX6Pz1423JpsiZTmp = -9, myX6M1423JpsiZTmp = -9;




									if(muon1TT.charge()+muon2TT.charge()==0)  {

										muonP12.push_back(pFactory.particle(muon1TT, muon_mass, chi, ndf, muon_sigma));
										muonP12.push_back(pFactory.particle(muon2TT, muon_mass, chi, ndf, muon_sigma));
										muonP34.push_back(pFactory.particle(muon3TT, muon_mass, chi, ndf, muon_sigma));
										muonP34.push_back(pFactory.particle(muon4TT, muon_mass, chi, ndf, muon_sigma));

										///Reconstruct J/Psi decay///
										RefCountedKinematicTree Jpsi1 = kpvFitter.fit(muonP12);
										RefCountedKinematicTree Jpsi2 = kpvFitter.fit(muonP34);

									RefCountedKinematicTree Jpsi1noMCZ = kpvFitter.fit(muonP12);
									RefCountedKinematicTree Jpsi2noMCZ = kpvFitter.fit(muonP34);

										////Start robust check if hypothetical vrtx is compatible with particles  
										if (Jpsi1->isValid() && Jpsi2->isValid()) //continue;
										{
											trackJpsi1.push_back(recoMu1); trackJpsi1.push_back(recoMu2);
											tmpJpsi1hitVrtx = GetHitsBefore(iSetup,trackJpsi1,Jpsi1);
											tmpJpsi1missVrtx = GetMissesAfter(iSetup,trackJpsi1,Jpsi1);

											trackJpsi2.push_back(recoMu3); trackJpsi2.push_back(recoMu4);
											tmpJpsi2hitVrtx = GetHitsBefore(iSetup,trackJpsi2,Jpsi2);
											tmpJpsi2missVrtx = GetMissesAfter(iSetup,trackJpsi2,Jpsi2);

											////the Not constrained J/psi fit
											Jpsi1->movePointerToTheTop();
											Jpsi2->movePointerToTheTop();
											RefCountedKinematicParticle Jpsi1_part = Jpsi1->currentParticle();
											RefCountedKinematicParticle Jpsi2_part = Jpsi2->currentParticle();	
											RefCountedKinematicVertex myJpsi1DecayVtx = Jpsi1->currentDecayVertex();
											RefCountedKinematicVertex myJpsi2DecayVtx = Jpsi2->currentDecayVertex();
											SVector3 myJpsi1Jpsi2distanceVector2DDXY( myJpsi1DecayVtx->position().x() -myJpsi2DecayVtx->position().x(), myJpsi1DecayVtx->position().y() -myJpsi2DecayVtx->position().y(), 0 );
											myJpsi1Jpsi2DisXYtmp = ROOT::Math::Mag(myJpsi1Jpsi2distanceVector2DDXY);
											SVector3 myJpsi1Jpsi2distanceVector2DDZ( 0, 0, myJpsi1DecayVtx->position().z() -myJpsi2DecayVtx->position().z() );
											myJpsi1Jpsi2DisZtmp = ROOT::Math::Mag(myJpsi1Jpsi2distanceVector2DDZ);

											tmpCTauJpsi1 = GetcTau(myJpsi1DecayVtx,Jpsi1_part,theBeamSpotV);
											tmpCTauErrJpsi1 = GetcTauErr(myJpsi1DecayVtx,Jpsi1_part,theBeamSpotV);
											tmpCTauJpsi2 = GetcTau(myJpsi2DecayVtx,Jpsi2_part,theBeamSpotV);
											tmpCTauErrJpsi2 = GetcTauErr(myJpsi2DecayVtx,Jpsi2_part,theBeamSpotV);

											myJpsi1massmasstmp=Jpsi1_part->currentState().mass();
											myJpsi2massmasstmp=Jpsi2_part->currentState().mass();
											if(Jpsi1_part->currentState().kinematicParametersError().matrix()(6,6)>=0) 
											{myJpsi1massmasserrtmp=sqrt(Jpsi1_part->currentState().kinematicParametersError().matrix()(6,6));}
											if(Jpsi2_part->currentState().kinematicParametersError().matrix()(6,6)>=0) 
											{myJpsi2massmasserrtmp=sqrt(Jpsi2_part->currentState().kinematicParametersError().matrix()(6,6));}

											tmpJpsi1ChiProb = ChiSquaredProbability((double) (myJpsi1DecayVtx->chiSquared()), (double) (myJpsi1DecayVtx->degreesOfFreedom()));
											tmpJpsi2ChiProb = ChiSquaredProbability((double) (myJpsi2DecayVtx->chiSquared()), (double) (myJpsi2DecayVtx->degreesOfFreedom()));		

											//added by yik for various mass constraint
											if(doJPsiMassCost) {
												RefCountedKinematicTree Chi1_bTree;
												RefCountedKinematicParticle MyChi1_part;

                                                //added by hwen
                                                //JpsiZ assumption
                                                if(myJpsi1massmasstmp>myJpsi2massmasstmp)
                                                {
                                                    jp1 = myZmass;  jp_m_sigma1 = myZmasserr;
                                                    jp2 = myJmass;   jp_m_sigma2 = myJmasserr;
                                                }
                                                else
                                                {
                                                    jp2 = myZmass;  jp_m_sigma2 = myZmasserr;
                                                    jp1 = myJmass;   jp_m_sigma1 = myJmasserr;
                                                }
                                                jpsi_c1 = new MassKinematicConstraint(jp1,jp_m_sigma1);
                                                jpsi_c2 = new MassKinematicConstraint(jp2,jp_m_sigma2);
                                                RefCountedKinematicTree Jpsi1Z, Jpsi2Z;
                                                bool jpsi1ZOK = false, jpsi2ZOK = false;
                                                try{ Jpsi1Z = csFitter.fit(jpsi_c1,Jpsi1noMCZ); jpsi1ZOK = true; }
                                                catch (VertexException const& x) {   }
                                                try{ Jpsi2Z = csFitter.fit(jpsi_c2,Jpsi2noMCZ); jpsi2ZOK = true; }
                                                catch (VertexException const& x) {    }
                                                if(jpsi1ZOK && jpsi2ZOK && Jpsi1Z->isEmpty()!=true && Jpsi2Z->isEmpty()!=true) {
                                                    Jpsi1Z->movePointerToTheTop();
                                                    Jpsi2Z->movePointerToTheTop();
                                                    Jpsi1_part = Jpsi1Z->currentParticle();
                                                    Jpsi2_part = Jpsi2Z->currentParticle();
                                                    if( Chi_1.size()>0 ) { Chi_1.clear(); }
                                                    Chi_1.push_back(Jpsi1_part);
                                                    Chi_1.push_back(Jpsi2_part);
                                                    bool isagoodfit=true;
                                                    try{  Chi1_bTree = kpvFitter.fit(Chi_1); }
                                                    catch (VertexException const& x) { isagoodfit=false;  }
                                                    if(Chi1_bTree->isValid() && isagoodfit) {
                                                         //Jingqing Zhang added
                                                        Chi1_bTree->movePointerToTheTop();
                                                        RefCountedKinematicVertex myJpsi1Jpsi2Vertex = Chi1_bTree->currentDecayVertex();
                                                        my4muVtxCL1234JpsiZTmp = ChiSquaredProbability((double)myJpsi1Jpsi2Vertex->chiSquared(), (double)myJpsi1Jpsi2Vertex->degreesOfFreedom());
                                                        Chi1_bTree->movePointerToTheFirstChild();
                                                        RefCountedKinematicParticle jpsi1In2JpsiVertex = Chi1_bTree->currentParticle();
                                                        Chi1_bTree->movePointerToTheNextChild();
                                                        RefCountedKinematicParticle jpsi2In2JpsiVertex = Chi1_bTree->currentParticle();
                                                        KinematicParameters jpsi1KP = jpsi1In2JpsiVertex->currentState().kinematicParameters();
                                                        KinematicParameters jpsi2KP = jpsi2In2JpsiVertex->currentState().kinematicParameters();
                                                        myX1Px1234JpsiZTmp = jpsi1KP.momentum().x();
                                                        myX1Py1234JpsiZTmp = jpsi1KP.momentum().y();
                                                        myX1Pz1234JpsiZTmp = jpsi1KP.momentum().z();
                                                        myX1M1234JpsiZTmp = jpsi1In2JpsiVertex->currentState().mass();
                                                        myX2Px1234JpsiZTmp = jpsi2KP.momentum().x();
                                                        myX2Py1234JpsiZTmp = jpsi2KP.momentum().y();
                                                        myX2Pz1234JpsiZTmp = jpsi2KP.momentum().z();
                                                        myX2M1234JpsiZTmp = jpsi2In2JpsiVertex->currentState().mass();
                                                        //Jingqing Zhang added end
                                                        myJpsi1DecayVtx = Jpsi1Z->currentDecayVertex();
                                                        myJpsi2DecayVtx = Jpsi2Z->currentDecayVertex();
                                                        Chi1_bTree->movePointerToTheTop();
                                                        MyChi1_part = Chi1_bTree->currentParticle();
                                                        mymass1234JpsiZtmp=MyChi1_part->currentState().mass();
                                                        myX1JpsiZChiProbtmp = ChiSquaredProbability((double) (myJpsi1DecayVtx->chiSquared()), (double) (myJpsi1DecayVtx->degreesOfFreedom()));
                                                        myX2JpsiZChiProbtmp = ChiSquaredProbability((double) (myJpsi2DecayVtx->chiSquared()), (double) (myJpsi2DecayVtx->degreesOfFreedom()));
                                                    }
                                                }
                                                delete jpsi_c1; delete jpsi_c2;



                                               
											}//if(doJPsiMassCost)
											//end added by yik for various mass constraint
										}//if Jpsi1 and Jpsi2 valid		  
									} /// end if(track1+track2=0)

									if(muon1TT.charge()+muon3TT.charge()==0)  {
										muonP13.push_back(pFactory.particle(muon1TT, muon_mass, chi, ndf, muon_sigma));
										muonP13.push_back(pFactory.particle(muon3TT, muon_mass, chi, ndf, muon_sigma));
										muonP24.push_back(pFactory.particle(muon2TT, muon_mass, chi, ndf, muon_sigma));
										muonP24.push_back(pFactory.particle(muon4TT, muon_mass, chi, ndf, muon_sigma));

										///Reconstruct J/Psi decay///
										RefCountedKinematicTree Jpsi3 = kpvFitter.fit(muonP13);
										RefCountedKinematicTree Jpsi4 = kpvFitter.fit(muonP24);

									RefCountedKinematicTree Jpsi3noMCZ = kpvFitter.fit(muonP13);
									RefCountedKinematicTree Jpsi4noMCZ = kpvFitter.fit(muonP24);


										if (Jpsi3->isValid() && Jpsi4->isValid()) //continue;
										{
											///Start robust check if hypothetical vrtx is compatible with particles  
											trackJpsi3.push_back(recoMu1); trackJpsi3.push_back(recoMu3);
											tmpJpsi3hitVrtx = GetHitsBefore(iSetup,trackJpsi3,Jpsi3);
											tmpJpsi3missVrtx = GetMissesAfter(iSetup,trackJpsi3,Jpsi3);

											trackJpsi4.push_back(recoMu2); trackJpsi4.push_back(recoMu4);
											tmpJpsi4hitVrtx = GetHitsBefore(iSetup,trackJpsi4,Jpsi4);
											tmpJpsi4missVrtx = GetMissesAfter(iSetup,trackJpsi4,Jpsi4);

											Jpsi3->movePointerToTheTop();
											Jpsi4->movePointerToTheTop();
											RefCountedKinematicParticle Jpsi3_part = Jpsi3->currentParticle();
											RefCountedKinematicParticle Jpsi4_part = Jpsi4->currentParticle();
											RefCountedKinematicVertex myJpsi3DecayVtx = Jpsi3->currentDecayVertex();
											RefCountedKinematicVertex myJpsi4DecayVtx = Jpsi4->currentDecayVertex();
											SVector3 myJpsi3Jpsi4distanceVector2DDXY( myJpsi3DecayVtx->position().x() -myJpsi4DecayVtx->position().x() , myJpsi3DecayVtx->position().y() -myJpsi4DecayVtx->position().y() , 0 );
											myJpsi3Jpsi4DisXYtmp = ROOT::Math::Mag(myJpsi3Jpsi4distanceVector2DDXY);
											SVector3 myJpsi3Jpsi4distanceVector2DDZ( 0, 0, myJpsi3DecayVtx->position().z() -myJpsi4DecayVtx->position().z() );
											myJpsi3Jpsi4DisZtmp = ROOT::Math::Mag(myJpsi3Jpsi4distanceVector2DDZ);
											tmpCTauJpsi3 = GetcTau(myJpsi3DecayVtx,Jpsi3_part,theBeamSpotV);
											tmpCTauErrJpsi3 = GetcTauErr(myJpsi3DecayVtx,Jpsi3_part,theBeamSpotV);
											tmpCTauJpsi4 = GetcTau(myJpsi4DecayVtx,Jpsi4_part,theBeamSpotV);
											tmpCTauErrJpsi4 = GetcTauErr(myJpsi4DecayVtx,Jpsi4_part,theBeamSpotV);

											myJpsi3massmasstmp=Jpsi3_part->currentState().mass();
											myJpsi4massmasstmp=Jpsi4_part->currentState().mass();
											if(Jpsi3_part->currentState().kinematicParametersError().matrix()(6,6)>=0) 
											{myJpsi3massmasserrtmp=sqrt(Jpsi3_part->currentState().kinematicParametersError().matrix()(6,6));}
											if(Jpsi4_part->currentState().kinematicParametersError().matrix()(6,6)>=0) 
											{myJpsi4massmasserrtmp=sqrt(Jpsi4_part->currentState().kinematicParametersError().matrix()(6,6));}

											tmpJpsi3ChiProb = ChiSquaredProbability((double) (myJpsi3DecayVtx->chiSquared()), (double) (myJpsi3DecayVtx->degreesOfFreedom()));
											tmpJpsi4ChiProb = ChiSquaredProbability((double) (myJpsi4DecayVtx->chiSquared()), (double) (myJpsi4DecayVtx->degreesOfFreedom()));

											//added by yik for various mass constraint
											if(doJPsiMassCost) {
												RefCountedKinematicTree Chi2_bTree;
												RefCountedKinematicParticle MyChi2_part; 
												

                                                //added by hwen
                                                //JpsiZ assuption
                                                if(myJpsi3massmasstmp>myJpsi4massmasstmp)
                                                {
                                                    jp1 = myZmass;  jp_m_sigma1 = myZmasserr;
                                                    jp2 = myJmass;   jp_m_sigma2 = myJmasserr;
                                                }
                                                else
                                                {
                                                    jp2 = myZmass;  jp_m_sigma2 = myZmasserr;
                                                    jp1 = myJmass;   jp_m_sigma1 = myJmasserr;
                                                }
                                                jpsi_c1 = new MassKinematicConstraint(jp1,jp_m_sigma1);
                                                jpsi_c2 = new MassKinematicConstraint(jp2,jp_m_sigma2);
                                                RefCountedKinematicTree Jpsi3Z, Jpsi4Z;
                                                bool jpsi3ZOK = false, jpsi4ZOK = false;
                                                try{ Jpsi3Z = csFitter.fit(jpsi_c1,Jpsi3noMCZ); jpsi3ZOK = true; }
                                                catch (VertexException const& x) {   }
                                                try{ Jpsi4Z = csFitter.fit(jpsi_c2,Jpsi4noMCZ); jpsi4ZOK = true; }
                                                catch (VertexException const& x) {   }
                                                if(jpsi3ZOK && jpsi4ZOK && Jpsi3Z->isEmpty()!=true && Jpsi4Z->isEmpty()!=true) {
                                                    Jpsi3Z->movePointerToTheTop();
                                                    Jpsi4Z->movePointerToTheTop();
                                                    Jpsi3_part = Jpsi3Z->currentParticle();
                                                    Jpsi4_part = Jpsi4Z->currentParticle();
                                                    if( Chi_2.size()>0 ) { Chi_2.clear(); }
                                                    Chi_2.push_back(Jpsi3_part);
                                                    Chi_2.push_back(Jpsi4_part);
                                                    bool isagoodfit=true;
                                                    try{  Chi2_bTree = kpvFitter.fit(Chi_2); }
                                                    catch (VertexException const& x) {  isagoodfit=false;  }
                                                    if(isagoodfit && Chi2_bTree->isValid()) {
                                                        //Jingqing Zhang added
                                                        Chi2_bTree->movePointerToTheTop();
                                                        RefCountedKinematicVertex myJpsi3Jpsi4Vertex = Chi2_bTree->currentDecayVertex();
                                                        my4muVtxCL1324JpsiZTmp = ChiSquaredProbability((double)myJpsi3Jpsi4Vertex->chiSquared(), (double)myJpsi3Jpsi4Vertex->degreesOfFreedom());
                                                        Chi2_bTree->movePointerToTheFirstChild();
                                                        RefCountedKinematicParticle jpsi3In2JpsiVertex = Chi2_bTree->currentParticle();
                                                        Chi2_bTree->movePointerToTheNextChild();
                                                        RefCountedKinematicParticle jpsi4In2JpsiVertex = Chi2_bTree->currentParticle();
                                                        KinematicParameters jpsi3KP = jpsi3In2JpsiVertex->currentState().kinematicParameters();
                                                        KinematicParameters jpsi4KP = jpsi4In2JpsiVertex->currentState().kinematicParameters();
                                                        myX3Px1324JpsiZTmp = jpsi3KP.momentum().x();
                                                        myX3Py1324JpsiZTmp = jpsi3KP.momentum().y();
                                                        myX3Pz1324JpsiZTmp = jpsi3KP.momentum().z();
                                                        myX3M1324JpsiZTmp = jpsi3In2JpsiVertex->currentState().mass();
                                                        myX4Px1324JpsiZTmp = jpsi4KP.momentum().x();
                                                        myX4Py1324JpsiZTmp = jpsi4KP.momentum().y();
                                                        myX4Pz1324JpsiZTmp = jpsi4KP.momentum().z();
                                                        myX4M1324JpsiZTmp = jpsi4In2JpsiVertex->currentState().mass();
                                                        //Jingqing Zhang added end
                                                        myJpsi3DecayVtx = Jpsi3Z->currentDecayVertex();
                                                        myJpsi4DecayVtx = Jpsi4Z->currentDecayVertex();
                                                        Chi2_bTree->movePointerToTheTop();
                                                        MyChi2_part = Chi2_bTree->currentParticle();
                                                        mymass1324JpsiZtmp=MyChi2_part->currentState().mass();
                                                        myX3JpsiZChiProbtmp = ChiSquaredProbability((double) (myJpsi3DecayVtx->chiSquared()), (double) (myJpsi3DecayVtx->degreesOfFreedom()));
                                                        myX4JpsiZChiProbtmp = ChiSquaredProbability((double) (myJpsi4DecayVtx->chiSquared()), (double) (myJpsi4DecayVtx->degreesOfFreedom()));
                                                    }
                                                }
                                                delete jpsi_c1; delete jpsi_c2;


												
											}
											//end added by yik for various mass constraint

										} //if Jpsi3 Jpsi4 valid

									}/// if track1+track3 =0 


									if(muon1TT.charge()+muon4TT.charge()==0)  {
										muonP14.push_back(pFactory.particle(muon1TT, muon_mass, chi, ndf, muon_sigma));
										muonP14.push_back(pFactory.particle(muon4TT, muon_mass, chi, ndf, muon_sigma));
										muonP23.push_back(pFactory.particle(muon2TT, muon_mass, chi, ndf, muon_sigma));
										muonP23.push_back(pFactory.particle(muon3TT, muon_mass, chi, ndf, muon_sigma));

										///Reconstruct J/Psi decay///
										RefCountedKinematicTree Jpsi5 = kpvFitter.fit(muonP14);
										RefCountedKinematicTree Jpsi6 = kpvFitter.fit(muonP23);

									RefCountedKinematicTree Jpsi5noMCZ = kpvFitter.fit(muonP14);
									RefCountedKinematicTree Jpsi6noMCZ = kpvFitter.fit(muonP23);

										if (Jpsi5->isValid() && Jpsi6->isValid()) //continue;
										{
											///Start robust check if hypothetical vrtx is compatible with particles  
											trackJpsi5.push_back(recoMu1); trackJpsi5.push_back(recoMu4);
											tmpJpsi5hitVrtx = GetHitsBefore(iSetup,trackJpsi5,Jpsi5);
											tmpJpsi5missVrtx = GetMissesAfter(iSetup,trackJpsi5,Jpsi5);

											trackJpsi6.push_back(recoMu2); trackJpsi6.push_back(recoMu3);
											tmpJpsi6hitVrtx = GetHitsBefore(iSetup,trackJpsi6,Jpsi6);
											tmpJpsi6missVrtx = GetMissesAfter(iSetup,trackJpsi6,Jpsi6);

											Jpsi5->movePointerToTheTop();
											Jpsi6->movePointerToTheTop();
											RefCountedKinematicParticle Jpsi5_part = Jpsi5->currentParticle();
											RefCountedKinematicParticle Jpsi6_part = Jpsi6->currentParticle();
											RefCountedKinematicVertex myJpsi5DecayVtx = Jpsi5->currentDecayVertex();
											RefCountedKinematicVertex myJpsi6DecayVtx = Jpsi6->currentDecayVertex();
											SVector3 myJpsi5Jpsi6distanceVector2DDXY( myJpsi5DecayVtx->position().x() -myJpsi6DecayVtx->position().x() , myJpsi5DecayVtx->position().y() -myJpsi6DecayVtx->position().y() , 0 );
											myJpsi5Jpsi6DisXYtmp = ROOT::Math::Mag(myJpsi5Jpsi6distanceVector2DDXY);
											SVector3 myJpsi5Jpsi6distanceVector2DDZ( 0, 0, myJpsi5DecayVtx->position().z() -myJpsi6DecayVtx->position().z()  );
											myJpsi5Jpsi6DisZtmp = ROOT::Math::Mag(myJpsi5Jpsi6distanceVector2DDZ);
											tmpCTauJpsi5 = GetcTau(myJpsi5DecayVtx,Jpsi5_part,theBeamSpotV);
											tmpCTauErrJpsi5 = GetcTauErr(myJpsi5DecayVtx,Jpsi5_part,theBeamSpotV);
											tmpCTauJpsi6 = GetcTau(myJpsi6DecayVtx,Jpsi6_part,theBeamSpotV);
											tmpCTauErrJpsi6 = GetcTauErr(myJpsi6DecayVtx,Jpsi6_part,theBeamSpotV);

											myJpsi5massmasstmp=Jpsi5_part->currentState().mass();
											myJpsi6massmasstmp=Jpsi6_part->currentState().mass();
											if(Jpsi5_part->currentState().kinematicParametersError().matrix()(6,6)>=0) 
											{myJpsi5massmasserrtmp=sqrt(Jpsi5_part->currentState().kinematicParametersError().matrix()(6,6));}
											if(Jpsi6_part->currentState().kinematicParametersError().matrix()(6,6)>=0) 
											{myJpsi6massmasserrtmp=sqrt(Jpsi6_part->currentState().kinematicParametersError().matrix()(6,6));}

											tmpJpsi5ChiProb = ChiSquaredProbability((double) (myJpsi5DecayVtx->chiSquared()), (double) (myJpsi5DecayVtx->degreesOfFreedom()));
											tmpJpsi6ChiProb = ChiSquaredProbability((double) (myJpsi6DecayVtx->chiSquared()), (double) (myJpsi6DecayVtx->degreesOfFreedom()));

											//added by yik for various mass constraint
											if(doJPsiMassCost) {
												RefCountedKinematicTree Chi3_bTree;
												RefCountedKinematicParticle MyChi3_part; 
												
                                                //added by hwen
                                                //JpsiZ assuption
                                                if(myJpsi5massmasstmp>myJpsi6massmasstmp)
                                                {
                                                    jp1 = myZmass;  jp_m_sigma1 = myZmasserr;
                                                    jp2 = myJmass;   jp_m_sigma2 = myJmasserr;
                                                }
                                                else
                                                {
                                                    jp2 = myZmass;  jp_m_sigma2 = myZmasserr;
                                                    jp1 = myJmass;   jp_m_sigma1 = myJmasserr;
                                                }
                                                jpsi_c1 = new MassKinematicConstraint(jp1,jp_m_sigma1);
                                                jpsi_c2 = new MassKinematicConstraint(jp2,jp_m_sigma2);
                                                RefCountedKinematicTree Jpsi5Z, Jpsi6Z;
                                                bool jpsi5ZOK = false, jpsi6ZOK = false;
                                                try{ Jpsi5Z = csFitter.fit(jpsi_c1,Jpsi5noMCZ); jpsi5ZOK = true; }
                                                catch (VertexException const& x) {   }
                                                try{ Jpsi6Z = csFitter.fit(jpsi_c2,Jpsi6noMCZ); jpsi6ZOK = true; }
                                                catch (VertexException const& x) {   }
                                                if(jpsi5ZOK && jpsi6ZOK && Jpsi5Z->isEmpty()!=true && Jpsi6Z->isEmpty()!=true) {
                                                    Jpsi5Z->movePointerToTheTop();
                                                    Jpsi6Z->movePointerToTheTop();
                                                    Jpsi5_part = Jpsi5Z->currentParticle();
                                                    Jpsi6_part = Jpsi6Z->currentParticle();
                                                    if( Chi_3.size()>0 ) { Chi_3.clear(); }
                                                    Chi_3.push_back(Jpsi5_part);
                                                    Chi_3.push_back(Jpsi6_part);
                                                    bool isagoodfit = true;
                                                    try{  Chi3_bTree = kpvFitter.fit(Chi_3); }
                                                    catch (VertexException const& x) {  isagoodfit = false; }
                                                    if(isagoodfit && Chi3_bTree->isValid()) {
                                                        //Jingqing Zhang added
                                                        Chi3_bTree->movePointerToTheTop();
                                                        RefCountedKinematicVertex myJpsi5Jpsi6Vertex = Chi3_bTree->currentDecayVertex();
                                                        my4muVtxCL1423JpsiZTmp = ChiSquaredProbability((double)myJpsi5Jpsi6Vertex->chiSquared(), (double)myJpsi5Jpsi6Vertex->degreesOfFreedom());
                                                        Chi3_bTree->movePointerToTheFirstChild();
                                                        RefCountedKinematicParticle jpsi5In2JpsiVertex = Chi3_bTree->currentParticle();
                                                        Chi3_bTree->movePointerToTheNextChild();
                                                        RefCountedKinematicParticle jpsi6In2JpsiVertex = Chi3_bTree->currentParticle();
                                                        KinematicParameters jpsi5KP = jpsi5In2JpsiVertex->currentState().kinematicParameters();
                                                        KinematicParameters jpsi6KP = jpsi6In2JpsiVertex->currentState().kinematicParameters();
                                                        myX5Px1423JpsiZTmp = jpsi5KP.momentum().x();
                                                        myX5Py1423JpsiZTmp = jpsi5KP.momentum().y();
                                                        myX5Pz1423JpsiZTmp = jpsi5KP.momentum().z();
                                                        myX5M1423JpsiZTmp = jpsi5In2JpsiVertex->currentState().mass();
                                                        myX6Px1423JpsiZTmp = jpsi6KP.momentum().x();
                                                        myX6Py1423JpsiZTmp = jpsi6KP.momentum().y();
                                                        myX6Pz1423JpsiZTmp = jpsi6KP.momentum().z();
                                                        myX6M1423JpsiZTmp = jpsi6In2JpsiVertex->currentState().mass();
                                                        //Jingqing Zhang added end
                                                        myJpsi5DecayVtx = Jpsi5Z->currentDecayVertex();
                                                        myJpsi6DecayVtx = Jpsi6Z->currentDecayVertex();
                                                        Chi3_bTree->movePointerToTheTop();
                                                        MyChi3_part = Chi3_bTree->currentParticle();
                                                        mymass1423JpsiZtmp=MyChi3_part->currentState().mass();
                                                        myX5JpsiZChiProbtmp = ChiSquaredProbability((double) (myJpsi5DecayVtx->chiSquared()), (double) (myJpsi5DecayVtx->degreesOfFreedom()));
                                                        myX6JpsiZChiProbtmp = ChiSquaredProbability((double) (myJpsi6DecayVtx->chiSquared()), (double) (myJpsi6DecayVtx->degreesOfFreedom()));
                                                    }
                                                }
                                                delete jpsi_c1; delete jpsi_c2;

											}
											//end added by yik for various mass constraint  to be chekced by zhang



										}//if Jpsi5 and Jpsi6 valid
									} /// track1+track4


									////////////////////////////////////////////////////////////////////////////////////////////////////////////
									////////////////////////Mass constraint fit ends here/////////////////////////////////////////////////////
									////////////////////////////////////////////////////////////////////////////////////////////////////////////

									/////////////////////////////////////////
									// Fill the jtree vectors

								My1234JpsiDisXY->push_back(myJpsi1Jpsi2DisXYtmp);
									My1324JpsiDisXY->push_back(myJpsi3Jpsi4DisXYtmp);
									My1423JpsiDisXY->push_back(myJpsi5Jpsi6DisXYtmp);
									My1234JpsiDisZ->push_back(myJpsi1Jpsi2DisZtmp);
									My1324JpsiDisZ->push_back(myJpsi3Jpsi4DisZtmp);   
									My1423JpsiDisZ->push_back(myJpsi5Jpsi6DisZtmp);   

									MyJpsi1CTau_Mu12->push_back(tmpCTauJpsi1);
									MyJpsi1CTauErr_Mu12->push_back(tmpCTauErrJpsi1);
									MyJpsi1ChiProb_Mu12->push_back(tmpJpsi1ChiProb);
									MyJpsi1HitsBeforeMu12->push_back(tmpJpsi1hitVrtx);
									MyJpsi1MissAfterMu12->push_back(tmpJpsi1missVrtx);

									MyJpsi2CTau_Mu34->push_back(tmpCTauJpsi2);
									MyJpsi2CTauErr_Mu34->push_back(tmpCTauErrJpsi2);
									MyJpsi2ChiProb_Mu34->push_back(tmpJpsi2ChiProb);
									MyJpsi2HitsBeforeMu34->push_back(tmpJpsi2hitVrtx);
									MyJpsi2MissAfterMu34->push_back(tmpJpsi2missVrtx);

									MyJpsi3CTau_Mu13->push_back(tmpCTauJpsi3);
									MyJpsi3CTauErr_Mu13->push_back(tmpCTauErrJpsi3);
									MyJpsi3ChiProb_Mu13->push_back(tmpJpsi3ChiProb);
									MyJpsi3HitsBeforeMu13->push_back(tmpJpsi3hitVrtx);
									MyJpsi3MissAfterMu13->push_back(tmpJpsi3missVrtx);

									MyJpsi4CTau_Mu24->push_back(tmpCTauJpsi4);
									MyJpsi4CTauErr_Mu24->push_back(tmpCTauErrJpsi4);
									MyJpsi4ChiProb_Mu24->push_back(tmpJpsi4ChiProb);
									MyJpsi4HitsBeforeMu24->push_back(tmpJpsi4hitVrtx);
									MyJpsi4MissAfterMu24->push_back(tmpJpsi4missVrtx);

									MyJpsi5CTau_Mu14->push_back(tmpCTauJpsi5);
									MyJpsi5CTauErr_Mu14->push_back(tmpCTauErrJpsi5);
									MyJpsi5ChiProb_Mu14->push_back(tmpJpsi5ChiProb);
									MyJpsi5HitsBeforeMu14->push_back(tmpJpsi5hitVrtx);
									MyJpsi5MissAfterMu14->push_back(tmpJpsi5missVrtx);

									MyJpsi6CTau_Mu23->push_back(tmpCTauJpsi6);
									MyJpsi6CTauErr_Mu23->push_back(tmpCTauErrJpsi6);
									MyJpsi6ChiProb_Mu23->push_back(tmpJpsi6ChiProb);
									MyJpsi6HitsBeforeMu23->push_back(tmpJpsi6hitVrtx);
									MyJpsi6MissAfterMu23->push_back(tmpJpsi6missVrtx);

									MyHitBeforeVrtx->push_back(myHitBeforetmp);
									MyMissAfterVrtx->push_back(myMissAftertmp);
									MyFourMuonCTau->push_back(tmpCTauFourMuon);
									MyFourMuonCTauErr->push_back(tmpCTauErrFourMuon);

									MyFourMuonMass->push_back(myFourMuontmp);
									MyFourMuonMassErr->push_back(myFourMuontmpErr);

									MyJpsi1Mass_Mu12->push_back( myJpsi1massmasstmp );
									MyJpsi1MassErr_Mu12->push_back( myJpsi1massmasserrtmp );
									MyJpsi2Mass_Mu34->push_back( myJpsi2massmasstmp );
									MyJpsi2MassErr_Mu34->push_back( myJpsi2massmasserrtmp );
									MyJpsi3Mass_Mu13->push_back( myJpsi3massmasstmp );
									MyJpsi3MassErr_Mu13->push_back( myJpsi3massmasserrtmp );
									MyJpsi4Mass_Mu24->push_back( myJpsi4massmasstmp );
									MyJpsi4MassErr_Mu24->push_back( myJpsi4massmasserrtmp );
									MyJpsi5Mass_Mu14->push_back( myJpsi5massmasstmp );
									MyJpsi5MassErr_Mu14->push_back( myJpsi5massmasserrtmp );
									MyJpsi6Mass_Mu23->push_back( myJpsi6massmasstmp );
									MyJpsi6MassErr_Mu23->push_back( myJpsi6massmasserrtmp );

									MyFourMuonsigmaRvtxMag2D->push_back(MyFourMuonsigmaRvtxMag2DDtmp);
									MyFourMuonFLSig->push_back( MyFourMuonFLSigtmp);
									MyFourMuoncosAlpha->push_back( cosAlphatmp );
									MyFourMuonrVtxMag2D->push_back(MyFourMuonrVtxMag2DD);
									MyFourMuonTrkIsoOverFourMuSumpt->push_back(myTrkIsoOverFourMuSumpttmp);
									MyFourMuonTrkIsoOverFourMuVectpt->push_back(myTrkIsoOverFourMuVectpttmp);

									MyFourMuonDecayVtxX->push_back(myFourMuonVtxXtmp);
									MyFourMuonDecayVtxY->push_back(myFourMuonVtxYtmp);
									MyFourMuonDecayVtxZ->push_back(myFourMuonVtxZtmp);

									MyFourMuonDecayVtxXE->push_back(myFourMuonVtxXEtmp);
									MyFourMuonDecayVtxYE->push_back(myFourMuonVtxYEtmp);
									MyFourMuonDecayVtxZE->push_back(myFourMuonVtxZEtmp);
									MyFourMuonVtxCL->push_back(myFourMuonVtxCLtmp);

									MyFourMuonVtxC2->push_back(myFourMuonVtxCL2tmp);

									MyFourMuonPx->push_back(myFourMuonPxtmp);
									MyFourMuonPy->push_back(myFourMuonPytmp);
									MyFourMuonPz->push_back(myFourMuonPztmp);
									MyFourMuonMu1Idx->push_back(std::distance(thePATMuonHandle->begin(), iMuon1));
									MyFourMuonMu2Idx->push_back(std::distance(thePATMuonHandle->begin(), iMuon2));
									MyFourMuonMu3Idx->push_back(std::distance(thePATMuonHandle->begin(), iMuon3));
									MyFourMuonMu4Idx->push_back(std::distance(thePATMuonHandle->begin(), iMuon4));

									MyFourMuonMu4Px->push_back(myMu4Pxtmp);
									MyFourMuonMu4Py->push_back(myMu4Pytmp);
									MyFourMuonMu4Pz->push_back(myMu4Pztmp);
									MyFourMuonMu4fChi2->push_back(myMu4Chi2tmp);
									MyFourMuonMu4fNDF->push_back(myMu4NDFtmp);

									MyFourMuonMu3Px->push_back(myMu3Pxtmp);
									MyFourMuonMu3Py->push_back(myMu3Pytmp);
									MyFourMuonMu3Pz->push_back(myMu3Pztmp);
									MyFourMuonMu3fChi2->push_back(myMu3Chi2tmp);
									MyFourMuonMu3fNDF->push_back(myMu3NDFtmp);

									MyFourMuonMu2Px->push_back(myMu2Pxtmp);
									MyFourMuonMu2Py->push_back(myMu2Pytmp);
									MyFourMuonMu2Pz->push_back(myMu2Pztmp);
									MyFourMuonMu2fChi2->push_back(myMu2Chi2tmp);
									MyFourMuonMu2fNDF->push_back(myMu2NDFtmp);

									MyFourMuonMu1Px->push_back(myMu1Pxtmp);
									MyFourMuonMu1Py->push_back(myMu1Pytmp);
									MyFourMuonMu1Pz->push_back(myMu1Pztmp);	    
									MyFourMuonMu1fChi2->push_back(myMu1Chi2tmp);
									MyFourMuonMu1fNDF->push_back(myMu1NDFtmp);

									//new mass constraint variables to be chekced by zhang
									mymass1234JpsiZ->push_back(mymass1234JpsiZtmp); 
									mymass1324JpsiZ->push_back(mymass1324JpsiZtmp); 
									mymass1423JpsiZ->push_back(mymass1423JpsiZtmp); 
									myX1JpsiZChiProb->push_back(myX1JpsiZChiProbtmp); 
									myX2JpsiZChiProb->push_back(myX2JpsiZChiProbtmp); 
                                    myX3JpsiZChiProb->push_back(myX3JpsiZChiProbtmp);
                                    myX4JpsiZChiProb->push_back(myX4JpsiZChiProbtmp);
                                    myX5JpsiZChiProb->push_back(myX5JpsiZChiProbtmp);
                                    myX6JpsiZChiProb->push_back(myX6JpsiZChiProbtmp);
									//new mass constraint variables

                                    //added by hwen
                                    //JpsiZ
                                    my4muVtxCL1234JpsiZ->push_back(my4muVtxCL1234JpsiZTmp);
                                    myX1Px1234JpsiZ->push_back(myX1Px1234JpsiZTmp);
                                    myX1Py1234JpsiZ->push_back(myX1Py1234JpsiZTmp);
                                    myX1Pz1234JpsiZ->push_back(myX1Pz1234JpsiZTmp);
                                    myX1M1234JpsiZ->push_back(myX1M1234JpsiZTmp);
                                    myX2Px1234JpsiZ->push_back(myX2Px1234JpsiZTmp);
                                    myX2Py1234JpsiZ->push_back(myX2Py1234JpsiZTmp);
                                    myX2Pz1234JpsiZ->push_back(myX2Pz1234JpsiZTmp);
                                    myX2M1234JpsiZ->push_back(myX2M1234JpsiZTmp);
                                    my4muVtxCL1324JpsiZ->push_back(my4muVtxCL1324JpsiZTmp);
                                    myX3Px1324JpsiZ->push_back(myX3Px1324JpsiZTmp);
                                    myX3Py1324JpsiZ->push_back(myX3Py1324JpsiZTmp);
                                    myX3Pz1324JpsiZ->push_back(myX3Pz1324JpsiZTmp);
                                    myX3M1324JpsiZ->push_back(myX3M1324JpsiZTmp);
                                    myX4Px1324JpsiZ->push_back(myX4Px1324JpsiZTmp);
                                    myX4Py1324JpsiZ->push_back(myX4Py1324JpsiZTmp);
                                    myX4Pz1324JpsiZ->push_back(myX4Pz1324JpsiZTmp);
                                    myX4M1324JpsiZ->push_back(myX4M1324JpsiZTmp);
                                    my4muVtxCL1423JpsiZ->push_back(my4muVtxCL1423JpsiZTmp);
                                    myX5Px1423JpsiZ->push_back(myX5Px1423JpsiZTmp);
                                    myX5Py1423JpsiZ->push_back(myX5Py1423JpsiZTmp);
                                    myX5Pz1423JpsiZ->push_back(myX5Pz1423JpsiZTmp);
                                    myX5M1423JpsiZ->push_back(myX5M1423JpsiZTmp);
                                    myX6Px1423JpsiZ->push_back(myX6Px1423JpsiZTmp);
                                    myX6Py1423JpsiZ->push_back(myX6Py1423JpsiZTmp);
                                    myX6Pz1423JpsiZ->push_back(myX6Pz1423JpsiZTmp);
                                    myX6M1423JpsiZ->push_back(myX6M1423JpsiZTmp);
                                    //end added by hwen

								MyFourMuonChg->push_back(iMuon1->charge()+iMuon2->charge()+iMuon3->charge()+iMuon4->charge());
								MyFourMuonTrigMatch->push_back(false);
								MyFourMuonOverlap12->push_back(-9); MyFourMuonOverlap13->push_back(-9); MyFourMuonOverlap14->push_back(-9);
								MyFourMuonOverlap23->push_back(-9); MyFourMuonOverlap24->push_back(-9); MyFourMuonOverlap34->push_back(-9);
								MyFourMuonSharedSeg12->push_back(-9); MyFourMuonSharedSeg13->push_back(-9); MyFourMuonSharedSeg14->push_back(-9);
								MyFourMuonSharedSeg23->push_back(-9); MyFourMuonSharedSeg24->push_back(-9); MyFourMuonSharedSeg34->push_back(-9);

								++nMyFourMuon;
								++dbgFourMuStored;
									muonParticles.clear();
								}// 4th loop over muons (look for mu-)
							}// 3rd loop over muons (look for mu-)
						}// 2nd loop over muons (look for mu-)
					}                       // first loop over muons (look for mu+)
				}                           // if four muons
			} //if two muons    

			// fill the tree and clear the vectors

			// hwen add cut
			{
				hwencut = passEventGate;
				gFourMuCutFlow.muNullTrack += dbgMuonNullTrack;
				gFourMuCutFlow.muPtFail += dbgMuonPtFail;
				gFourMuCutFlow.muChiFail += dbgMuonChiFail;
				gFourMuCutFlow.muDxyFail += dbgMuonDxyFail;
				gFourMuCutFlow.muDzFail += dbgMuonDzFail;
				gFourMuCutFlow.muPixFail += dbgMuonPixFail;
				gFourMuCutFlow.muStripFail += dbgMuonStripFail;
				gFourMuCutFlow.muTypeFail += dbgMuonTypeFail;
				gFourMuCutFlow.fourMuRawComb += dbgFourMuRawComb;
				gFourMuCutFlow.fourMuChargePass += dbgFourMuChargePass;
				gFourMuCutFlow.fourMuVtxFitTried += dbgFourMuVtxFitTried;
				gFourMuCutFlow.fourMuVtxFitValid += dbgFourMuVtxFitValid;
				gFourMuCutFlow.fourMuVtxFitInvalid += dbgFourMuVtxFitInvalid;
				gFourMuCutFlow.fourMuAdaptiveVtxFitTried += dbgFourMuAdaptiveVtxFitTried;
				gFourMuCutFlow.fourMuAdaptiveVtxFitValid += dbgFourMuAdaptiveVtxFitValid;
				gFourMuCutFlow.fourMuAdaptiveVtxFitInvalid += dbgFourMuAdaptiveVtxFitInvalid;
				gFourMuCutFlow.fourMuAdaptiveVtxFitException += dbgFourMuAdaptiveVtxFitException;
				gFourMuCutFlow.fourMuStored += dbgFourMuStored;
				if (Debug_ || (thePATMuonHandle->size() >= 4 && nMyFourMuon == 0)) {
					std::cout << "[MultiLepPAT 4mu cutflow] run=" << runNum
					          << " lumi=" << lumiNum
					          << " event=" << evtNum
					          << " nPATMuon=" << thePATMuonHandle->size()
					          << " nMu=" << nMu
					          << " nSoft=" << numSoftMuons << "/" << nSoft_c
					          << " nTight=" << numTightMuons << "/" << nTight_c
					          << " eventPass=" << hwencut
					          << " muPass1234=" << dbgMuon1Pass << ","
					          << dbgMuon2Pass << "," << dbgMuon3Pass << ","
					          << dbgMuon4Pass
					          << " muFail(null,pt,chi,dxy,dz,pix,strip,type)="
					          << dbgMuonNullTrack << "," << dbgMuonPtFail << ","
					          << dbgMuonChiFail << "," << dbgMuonDxyFail << ","
					          << dbgMuonDzFail << "," << dbgMuonPixFail << ","
					          << dbgMuonStripFail << "," << dbgMuonTypeFail
					          << " fourMu(raw,charge,vtxTry,vtxValid,stored)="
					          << dbgFourMuRawComb << "," << dbgFourMuChargePass
					          << "," << dbgFourMuVtxFitTried << ","
					          << dbgFourMuVtxFitValid << "," << dbgFourMuStored
					          << " vtxInvalid=" << dbgFourMuVtxFitInvalid
					          << " adaptive(try,valid,invalid,exception)="
					          << dbgFourMuAdaptiveVtxFitTried << ","
					          << dbgFourMuAdaptiveVtxFitValid << ","
					          << dbgFourMuAdaptiveVtxFitInvalid << ","
					          << dbgFourMuAdaptiveVtxFitException
					          << std::endl;
				}
				//MyFourMuonVtxCL
				if(hwencut){
					X_One_Tree_->Fill();
				}
		
			}

			if (Debug_) {
			}

			trigRes->clear(); trigNames->clear(); L1TT->clear(); MatchTriggerNames->clear(); 
			muIsJpsiTrigMatch->clear(); 
			//muIsUpsTrigMatch->clear();
            muIsZTrigMatch->clear(); 
			runNum = 0; evtNum = 0; lumiNum = 0; nGoodPrimVtx = 0;
			priVtxX = 0; priVtxY = 0; priVtxZ = 0; priVtxXE = 0;  priVtxYE = 0; priVtxZE = 0; priVtxChiNorm = 0; priVtxChi = 0; priVtxCL = 0; mybxlumicorr =0; myrawbxlumi=0;

			nMu = 0;muPx->clear();muPy->clear();muPz->clear();muD0->clear();muD0E->clear();muDz->clear();muChi2->clear();muGlChi2->clear();
			mufHits->clear();muFirstBarrel->clear();muFirstEndCap->clear();muDzVtx->clear();muDxyVtx->clear();muNDF->clear();muGlNDF->clear();
			muPhits->clear();muShits->clear();muGlMuHits->clear();muType->clear();muQual->clear();muTrack->clear();muCharge->clear();muIsoratio->clear();
			munMatchedSeg->clear();
			muMVAMuonID->clear();   musegmentCompatibility->clear();
			
            muIsPatLooseMuon->clear();  muIsPatTightMuon->clear();  muIsPatSoftMuon->clear();  muIsPatMediumMuon->clear(); muIsPatHybridMuon->clear();
			muUpsVrtxMatch->clear(); muL3TriggerMatch->clear(); 

			nMyFourMuon = 0;MyFourMuonTrigMatch->clear(); MyFourMuonChg->clear(); MyFourMuonMass->clear(); MyFourMuonMassErr->clear(); MyFourMuonVtxCL->clear();MyFourMuonVtxC2->clear();
		////New Variables////
		My1234JpsiDisXY->clear(); My1324JpsiDisXY->clear(); My1423JpsiDisXY->clear();
			My1234JpsiDisZ->clear(); My1324JpsiDisZ->clear(); My1423JpsiDisZ->clear();
			MyHitBeforeVrtx->clear(); MyMissAfterVrtx->clear();
			MyJpsi1CTau_Mu12->clear();MyJpsi1CTauErr_Mu12->clear();MyJpsi1ChiProb_Mu12->clear();
			MyJpsi2CTau_Mu34->clear();MyJpsi2CTauErr_Mu34->clear();MyJpsi2ChiProb_Mu34->clear();
			MyJpsi3CTau_Mu13->clear();MyJpsi3CTauErr_Mu13->clear();MyJpsi3ChiProb_Mu13->clear();
			MyJpsi4CTau_Mu24->clear();MyJpsi4CTauErr_Mu24->clear();MyJpsi4ChiProb_Mu24->clear();
			MyJpsi5CTau_Mu14->clear();MyJpsi5CTauErr_Mu14->clear();MyJpsi5ChiProb_Mu14->clear();
			MyJpsi6CTau_Mu23->clear();MyJpsi6CTauErr_Mu23->clear();MyJpsi6ChiProb_Mu23->clear();
			MyJpsi1HitsBeforeMu12->clear();MyJpsi1MissAfterMu12->clear();
			MyJpsi2HitsBeforeMu34->clear();MyJpsi2MissAfterMu34->clear();
			MyJpsi3HitsBeforeMu13->clear();MyJpsi3MissAfterMu13->clear();
			MyJpsi4HitsBeforeMu24->clear();MyJpsi4MissAfterMu24->clear();
			MyJpsi5HitsBeforeMu14->clear();MyJpsi5MissAfterMu14->clear();
			MyJpsi6HitsBeforeMu23->clear();MyJpsi6MissAfterMu23->clear();
			MyFourMuonCTau->clear(); MyFourMuonCTauErr->clear();
			MyJpsi1Mass_Mu12->clear(); MyJpsi2Mass_Mu34->clear(); MyJpsi3Mass_Mu13->clear(); MyJpsi4Mass_Mu24->clear(); MyJpsi5Mass_Mu14->clear(); 
			MyJpsi6Mass_Mu23->clear();MyJpsi1MassErr_Mu12->clear(); MyJpsi2MassErr_Mu34->clear(); MyJpsi3MassErr_Mu13->clear();
			MyJpsi4MassErr_Mu24->clear(); MyJpsi5MassErr_Mu14->clear(); MyJpsi6MassErr_Mu23->clear();
			//////////////
			MyFourMuonPx->clear();MyFourMuonPy->clear();MyFourMuonPz->clear();MyFourMuonDecayVtxX->clear();MyFourMuonDecayVtxY->clear();
			MyFourMuonDecayVtxZ->clear();MyFourMuonDecayVtxXE->clear();MyFourMuonDecayVtxYE->clear();MyFourMuonDecayVtxZE->clear();
			MyFourMuonMu1Idx->clear();MyFourMuonMu2Idx->clear();MyFourMuonMu2Px->clear();MyFourMuonMu2Py->clear();MyFourMuonMu2Pz->clear();
			MyFourMuonMu1Px->clear();MyFourMuonMu1Py->clear();MyFourMuonMu1Pz->clear();MyFourMuonMu2fChi2->clear();MyFourMuonMu2fNDF->clear();
			MyFourMuonMu1fChi2->clear();MyFourMuonMu1fNDF->clear();MyFourMuoncosAlpha->clear(); MyFourMuonFLSig->clear();
			MyFourMuonrVtxMag2D->clear();MyFourMuonsigmaRvtxMag2D->clear(); MyFourMuonTrkIsoOverFourMuSumpt->clear(); MyFourMuonTrkIsoOverFourMuVectpt->clear();
			MyFourMuonMu3Idx->clear();MyFourMuonMu3Px->clear();MyFourMuonMu3Py->clear();MyFourMuonMu3Pz->clear();MyFourMuonMu3fChi2->clear();MyFourMuonMu3fNDF->clear();
			MyFourMuonMu4Idx->clear();MyFourMuonMu4Px->clear();MyFourMuonMu4Py->clear();MyFourMuonMu4Pz->clear();MyFourMuonMu4fChi2->clear();MyFourMuonMu4fNDF->clear();
			MyFourMuonOverlap12->clear();MyFourMuonOverlap13->clear(); MyFourMuonOverlap14->clear();
			MyFourMuonOverlap23->clear();MyFourMuonOverlap24->clear();MyFourMuonOverlap34->clear();
			MyFourMuonSharedSeg12->clear();MyFourMuonSharedSeg13->clear(); MyFourMuonSharedSeg14->clear();
			MyFourMuonSharedSeg23->clear();MyFourMuonSharedSeg24->clear();MyFourMuonSharedSeg34->clear();	

			//new mass constraint to be chekced by zhang
			mymass1234JpsiZ->clear(); 
			mymass1324JpsiZ->clear(); 
			mymass1423JpsiZ->clear(); 
			myX1JpsiZChiProb->clear(); 
			myX2JpsiZChiProb->clear(); 
            myX3JpsiZChiProb->clear();
            myX4JpsiZChiProb->clear();
            myX5JpsiZChiProb->clear();
            myX6JpsiZChiProb->clear();
			//
            
            //added by hwen
            //JpsiZ
            my4muVtxCL1234JpsiZ->clear();myX1Px1234JpsiZ->clear();myX1Py1234JpsiZ->clear();myX1Pz1234JpsiZ->clear();myX1M1234JpsiZ->clear();myX2Px1234JpsiZ->clear();myX2Py1234JpsiZ->clear();myX2Pz1234JpsiZ->clear();myX2M1234JpsiZ->clear();
            my4muVtxCL1324JpsiZ->clear();myX3Px1324JpsiZ->clear();myX3Py1324JpsiZ->clear();myX3Pz1324JpsiZ->clear();myX3M1324JpsiZ->clear();myX4Px1324JpsiZ->clear();myX4Py1324JpsiZ->clear();myX4Pz1324JpsiZ->clear();myX4M1324JpsiZ->clear();
            my4muVtxCL1423JpsiZ->clear();myX5Px1423JpsiZ->clear();myX5Py1423JpsiZ->clear();myX5Pz1423JpsiZ->clear();myX5M1423JpsiZ->clear();myX6Px1423JpsiZ->clear();myX6Py1423JpsiZ->clear();myX6Pz1423JpsiZ->clear();myX6M1423JpsiZ->clear();


			if(doMC)
			{
				nxJHUMC=0;
				JHUMC_xPdgId->clear(); JHUMCDau1PdgId->clear(); JHUMCDau2PdgId->clear();
				JHUMC_xPx->clear(); JHUMC_xPy->clear(); JHUMC_xPz->clear(); JHUMC_xM->clear(); JHUMC_xChg->clear();
				JHUMC_Dau1muPx->clear(); JHUMC_Dau1muPy->clear(); JHUMC_Dau1muPz->clear(); JHUMC_Dau1muM->clear(); JHUMC_Dau1muChg->clear();JHUMC_Dau1muPdgId->clear();
				JHUMC_Dau2muPx->clear(); JHUMC_Dau2muPy->clear(); JHUMC_Dau2muPz->clear(); JHUMC_Dau2muM->clear(); JHUMC_Dau2muChg->clear();JHUMC_Dau2muPdgId->clear();
			}




		}                               // analyze


		// ------------ method called once each job just before starting event loop  ------------
		void MultiLepPAT::beginRun(edm::Run const &iRun, edm::EventSetup const &iSetup) {
		}


		void MultiLepPAT::beginJob() {
			edm::Service < TFileService > fs;

			X_One_Tree_ = fs->make < TTree > ("X_data", "X(3872) Data");

			X_One_Tree_->Branch("TrigRes", &trigRes);
			X_One_Tree_->Branch("TrigNames", &trigNames);
			X_One_Tree_->Branch("MatchTriggerNames", &MatchTriggerNames);
			X_One_Tree_->Branch("L1TrigRes", &L1TT);

			X_One_Tree_->Branch("evtNum", &evtNum, "evtNum/i");
			X_One_Tree_->Branch("runNum", &runNum, "runNum/i");
			X_One_Tree_->Branch("lumiNum", &lumiNum, "lumiNum/i");
			X_One_Tree_->Branch("nGoodPrimVtx", &nGoodPrimVtx, "nGoodPrimVtx/i");

			// inst. lumi is here 
			X_One_Tree_->Branch("mybxlumicorr",&mybxlumicorr,"mybxlumicorr/f");
			X_One_Tree_->Branch("myrawbxlumi",&myrawbxlumi,"myrawbxlumi/f");

			X_One_Tree_->Branch("priVtxX", &priVtxX, "priVtxX/f");
			X_One_Tree_->Branch("priVtxY", &priVtxY, "priVtxY/f");
			X_One_Tree_->Branch("priVtxZ", &priVtxZ, "priVtxZ/f");
			X_One_Tree_->Branch("priVtxXE", &priVtxXE, "priVtxXE/f");
			X_One_Tree_->Branch("priVtxYE", &priVtxYE, "priVtxYE/f");
			X_One_Tree_->Branch("priVtxZE", &priVtxZE, "priVtxZE/f");
			X_One_Tree_->Branch("priVtxChiNorm", &priVtxChiNorm, "priVtxChiNorm/f");
			X_One_Tree_->Branch("priVtxChi", &priVtxChi, "priVtxChi/f");
			X_One_Tree_->Branch("priVtxCL", &priVtxCL, "priVtxCL/f");

			X_One_Tree_->Branch("nMu", &nMu, "nMu/i");
			X_One_Tree_->Branch("muPx", &muPx);
			X_One_Tree_->Branch("muPy", &muPy);
			X_One_Tree_->Branch("muPz", &muPz);
			X_One_Tree_->Branch("muD0", &muD0);
			X_One_Tree_->Branch("muD0E", &muD0E);
			X_One_Tree_->Branch("muDz", &muDz);
			X_One_Tree_->Branch("muChi2", &muChi2);
			X_One_Tree_->Branch("muGlChi2", &muGlChi2);
			X_One_Tree_->Branch("mufHits", &mufHits);
			X_One_Tree_->Branch("muFirstBarrel", &muFirstBarrel);
			X_One_Tree_->Branch("muFirstEndCap", &muFirstEndCap);
			X_One_Tree_->Branch("muDzVtx", &muDzVtx);
			X_One_Tree_->Branch("muDxyVtx", &muDxyVtx);
			X_One_Tree_->Branch("muNDF", &muNDF);
			X_One_Tree_->Branch("muGlNDF", &muGlNDF);
			X_One_Tree_->Branch("muPhits", &muPhits);
			X_One_Tree_->Branch("muShits", &muShits);
			X_One_Tree_->Branch("muGlMuHits", &muGlMuHits);
			X_One_Tree_->Branch("muType", &muType);
			X_One_Tree_->Branch("muQual", &muQual);
			X_One_Tree_->Branch("muTrack", &muTrack);
			X_One_Tree_->Branch("muCharge", &muCharge);
			X_One_Tree_->Branch("muIsoratio", &muIsoratio);
			X_One_Tree_->Branch("munMatchedSeg",&munMatchedSeg);
			//patmuonid
			X_One_Tree_->Branch("muIsPatLooseMuon",&muIsPatLooseMuon);
			X_One_Tree_->Branch("muIsPatTightMuon",&muIsPatTightMuon);
			X_One_Tree_->Branch("muIsPatSoftMuon",&muIsPatSoftMuon);
			X_One_Tree_->Branch("muIsPatMediumMuon",&muIsPatMediumMuon);
			X_One_Tree_->Branch("muIsPatHybridMuon",&muIsPatHybridMuon);

			X_One_Tree_->Branch("muIsJpsiTrigMatch", &muIsJpsiTrigMatch);
//			X_One_Tree_->Branch("muIsUpsTrigMatch", &muIsUpsTrigMatch);
			X_One_Tree_->Branch("muIsZTrigMatch", &muIsZTrigMatch);
			X_One_Tree_->Branch("muMVAMuonID", &muMVAMuonID);
			X_One_Tree_->Branch("musegmentCompatibility",&musegmentCompatibility);

			X_One_Tree_->Branch("muUpsVrtxMatch", &muUpsVrtxMatch);
			X_One_Tree_->Branch("muL3TriggerMatch", &muL3TriggerMatch);

			X_One_Tree_->Branch("nMyFourMuon", &nMyFourMuon, "nMyFourMuon/i");
			X_One_Tree_->Branch("MyFourMuonTrigMatch", &MyFourMuonTrigMatch);
			X_One_Tree_->Branch("MyFourMuonChg", &MyFourMuonChg);

			X_One_Tree_->Branch("MyFourMuonMass", &MyFourMuonMass);
			X_One_Tree_->Branch("MyFourMuonMassErr", &MyFourMuonMassErr);

			X_One_Tree_->Branch("MyFourMuonCTau", &MyFourMuonCTau); 
			X_One_Tree_->Branch("MyFourMuonCTauErr", &MyFourMuonCTauErr);
			//////////////// Vrtx Hit Pattern/////////////
			X_One_Tree_->Branch("MyHitBeforeVrtx", &MyHitBeforeVrtx);
			X_One_Tree_->Branch("MyMissAfterVrtx", &MyMissAfterVrtx);
		//////////////New Branches////////////////////
		X_One_Tree_->Branch("My1234JpsiDisXY",&My1234JpsiDisXY);
			X_One_Tree_->Branch("My1324JpsiDisXY",&My1324JpsiDisXY);
			X_One_Tree_->Branch("My1423JpsiDisXY",&My1423JpsiDisXY);
			X_One_Tree_->Branch("My1234JpsiDisZ",&My1234JpsiDisZ);
			X_One_Tree_->Branch("My1324JpsiDisZ",&My1324JpsiDisZ);
			X_One_Tree_->Branch("My1423JpsiDisZ",&My1423JpsiDisZ);

			X_One_Tree_->Branch("MyJpsi1CTau_Mu12",&MyJpsi1CTau_Mu12);
			X_One_Tree_->Branch("MyJpsi1CTauErr_Mu12",&MyJpsi1CTauErr_Mu12);
			X_One_Tree_->Branch("MyJpsi1ChiProb_Mu12",&MyJpsi1ChiProb_Mu12);
			X_One_Tree_->Branch("MyJpsi1HitsBeforeMu12",&MyJpsi1HitsBeforeMu12);
			X_One_Tree_->Branch("MyJpsi1MissAfterMu12",&MyJpsi1MissAfterMu12);

			X_One_Tree_->Branch("MyJpsi2CTau_Mu34",&MyJpsi2CTau_Mu34);
			X_One_Tree_->Branch("MyJpsi2CTauErr_Mu34",&MyJpsi2CTauErr_Mu34);
			X_One_Tree_->Branch("MyJpsi2ChiProb_Mu34",&MyJpsi2ChiProb_Mu34);
			X_One_Tree_->Branch("MyJpsi2HitsBeforeMu34",&MyJpsi2HitsBeforeMu34);
			X_One_Tree_->Branch("MyJpsi2MissAfterMu34",&MyJpsi2MissAfterMu34);

			X_One_Tree_->Branch("MyJpsi3CTau_Mu13",&MyJpsi3CTau_Mu13);
			X_One_Tree_->Branch("MyJpsi3CTauErr_Mu13",&MyJpsi3CTauErr_Mu13);
			X_One_Tree_->Branch("MyJpsi3ChiProb_Mu13",&MyJpsi3ChiProb_Mu13);
			X_One_Tree_->Branch("MyJpsi3HitsBeforeMu13",&MyJpsi3HitsBeforeMu13);
			X_One_Tree_->Branch("MyJpsi3MissAfterMu13",&MyJpsi3MissAfterMu13);

			X_One_Tree_->Branch("MyJpsi4CTau_Mu24",&MyJpsi4CTau_Mu24);
			X_One_Tree_->Branch("MyJpsi4CTauErr_Mu24",&MyJpsi4CTauErr_Mu24);
			X_One_Tree_->Branch("MyJpsi4ChiProb_Mu24",&MyJpsi4ChiProb_Mu24);
			X_One_Tree_->Branch("MyJpsi4HitsBeforeMu24",&MyJpsi4HitsBeforeMu24);
			X_One_Tree_->Branch("MyJpsi4MissAfterMu24",&MyJpsi4MissAfterMu24);


			X_One_Tree_->Branch("MyJpsi5CTau_Mu14",&MyJpsi5CTau_Mu14);
			X_One_Tree_->Branch("MyJpsi5CTauErr_Mu14",&MyJpsi5CTauErr_Mu14);
			X_One_Tree_->Branch("MyJpsi5ChiProb_Mu14",&MyJpsi5ChiProb_Mu14);
			X_One_Tree_->Branch("MyJpsi5HitsBeforeMu14",&MyJpsi5HitsBeforeMu14);
			X_One_Tree_->Branch("MyJpsi5MissAfterMu14",&MyJpsi5MissAfterMu14);


			X_One_Tree_->Branch("MyJpsi6CTau_Mu23",&MyJpsi6CTau_Mu23);
			X_One_Tree_->Branch("MyJpsi6CTauErr_Mu23",&MyJpsi6CTauErr_Mu23);
			X_One_Tree_->Branch("MyJpsi6ChiProb_Mu23",&MyJpsi6ChiProb_Mu23);
			X_One_Tree_->Branch("MyJpsi6HitsBeforeMu23",&MyJpsi6HitsBeforeMu23);
			X_One_Tree_->Branch("MyJpsi6MissAfterMu23",&MyJpsi6MissAfterMu23);

			X_One_Tree_->Branch("MyJpsi1Mass_Mu12",&MyJpsi1Mass_Mu12);
			X_One_Tree_->Branch("MyJpsi1MassErr_Mu12",&MyJpsi1MassErr_Mu12);
			X_One_Tree_->Branch("MyJpsi2Mass_Mu34",&MyJpsi2Mass_Mu34);
			X_One_Tree_->Branch("MyJpsi2MassErr_Mu34",&MyJpsi2MassErr_Mu34);
			X_One_Tree_->Branch("MyJpsi3Mass_Mu13",&MyJpsi3Mass_Mu13);
			X_One_Tree_->Branch("MyJpsi3MassErr_Mu13",&MyJpsi3MassErr_Mu13);
			X_One_Tree_->Branch("MyJpsi4Mass_Mu24",&MyJpsi4Mass_Mu24);
			X_One_Tree_->Branch("MyJpsi4MassErr_Mu24",&MyJpsi4MassErr_Mu24);
			X_One_Tree_->Branch("MyJpsi5Mass_Mu14",&MyJpsi5Mass_Mu14);
			X_One_Tree_->Branch("MyJpsi5MassErr_Mu14",&MyJpsi5MassErr_Mu14);
			X_One_Tree_->Branch("MyJpsi6Mass_Mu23",&MyJpsi6Mass_Mu23);
			X_One_Tree_->Branch("MyJpsi6MassErr_Mu23",&MyJpsi6MassErr_Mu23);


			X_One_Tree_->Branch("MyFourMuonOverlap12", &MyFourMuonOverlap12);
			X_One_Tree_->Branch("MyFourMuonOverlap13", &MyFourMuonOverlap13);
			X_One_Tree_->Branch("MyFourMuonOverlap14", &MyFourMuonOverlap14);
			X_One_Tree_->Branch("MyFourMuonOverlap23", &MyFourMuonOverlap23);
			X_One_Tree_->Branch("MyFourMuonOverlap24", &MyFourMuonOverlap24);
			X_One_Tree_->Branch("MyFourMuonOverlap34", &MyFourMuonOverlap34);
			X_One_Tree_->Branch("MyFourMuonSharedSeg12", &MyFourMuonSharedSeg12);
			X_One_Tree_->Branch("MyFourMuonSharedSeg13", &MyFourMuonSharedSeg13);
			X_One_Tree_->Branch("MyFourMuonSharedSeg14", &MyFourMuonSharedSeg14);
			X_One_Tree_->Branch("MyFourMuonSharedSeg23", &MyFourMuonSharedSeg23);
			X_One_Tree_->Branch("MyFourMuonSharedSeg24", &MyFourMuonSharedSeg24);
			X_One_Tree_->Branch("MyFourMuonSharedSeg34", &MyFourMuonSharedSeg34);


			X_One_Tree_->Branch("MyFourMuonVtxCL", &MyFourMuonVtxCL);
			X_One_Tree_->Branch("MyFourMuonVtxC2", &MyFourMuonVtxC2);
			X_One_Tree_->Branch("MyFourMuonPx", &MyFourMuonPx);
			X_One_Tree_->Branch("MyFourMuonPy", &MyFourMuonPy);
			X_One_Tree_->Branch("MyFourMuonPz", &MyFourMuonPz);    
			X_One_Tree_->Branch("MyFourMuonDecayVtxX", &MyFourMuonDecayVtxX);
			X_One_Tree_->Branch("MyFourMuonDecayVtxY", &MyFourMuonDecayVtxY);
			X_One_Tree_->Branch("MyFourMuonDecayVtxZ", &MyFourMuonDecayVtxZ);    
			X_One_Tree_->Branch("MyFourMuonDecayVtxXE", &MyFourMuonDecayVtxXE);
			X_One_Tree_->Branch("MyFourMuonDecayVtxYE", &MyFourMuonDecayVtxYE);
			X_One_Tree_->Branch("MyFourMuonDecayVtxZE", &MyFourMuonDecayVtxZE);    
			X_One_Tree_->Branch("MyFourMuonMu1Idx", &MyFourMuonMu1Idx);
			X_One_Tree_->Branch("MyFourMuonMu2Idx", &MyFourMuonMu2Idx);
			X_One_Tree_->Branch("MyFourMuonMu2Px", &MyFourMuonMu2Px);
			X_One_Tree_->Branch("MyFourMuonMu2Py", &MyFourMuonMu2Py);
			X_One_Tree_->Branch("MyFourMuonMu2Pz", &MyFourMuonMu2Pz);
			X_One_Tree_->Branch("MyFourMuonMu1Px", &MyFourMuonMu1Px);
			X_One_Tree_->Branch("MyFourMuonMu1Py", &MyFourMuonMu1Py);
			X_One_Tree_->Branch("MyFourMuonMu1Pz", &MyFourMuonMu1Pz);
			X_One_Tree_->Branch("MyFourMuonMu2fChi2", &MyFourMuonMu2fChi2);
			X_One_Tree_->Branch("MyFourMuonMu2fNDF", &MyFourMuonMu2fNDF);
			X_One_Tree_->Branch("MyFourMuonMu1fChi2", &MyFourMuonMu1fChi2);
			X_One_Tree_->Branch("MyFourMuonMu1fNDF", &MyFourMuonMu1fNDF);

			X_One_Tree_->Branch("MyFourMuoncosAlpha",&MyFourMuoncosAlpha);
			X_One_Tree_->Branch("MyFourMuonFLSig",&MyFourMuonFLSig);
			X_One_Tree_->Branch("MyFourMuonrVtxMag2D",&MyFourMuonrVtxMag2D);
			X_One_Tree_->Branch("MyFourMuonsigmaRvtxMag2D",&MyFourMuonsigmaRvtxMag2D);
			X_One_Tree_->Branch("MyFourMuonTrkIsoOverFourMuSumpt",&MyFourMuonTrkIsoOverFourMuSumpt);
			X_One_Tree_->Branch("MyFourMuonTrkIsoOverFourMuVectpt",&MyFourMuonTrkIsoOverFourMuVectpt);

			X_One_Tree_->Branch("MyFourMuonMu3fNDF", &MyFourMuonMu3fNDF);
			X_One_Tree_->Branch("MyFourMuonMu3Idx",&MyFourMuonMu3Idx);
			X_One_Tree_->Branch("MyFourMuonMu3Px",&MyFourMuonMu3Px);
			X_One_Tree_->Branch("MyFourMuonMu3Py",&MyFourMuonMu3Py);
			X_One_Tree_->Branch("MyFourMuonMu3Pz",&MyFourMuonMu3Pz);
			X_One_Tree_->Branch("MyFourMuonMu3fChi2",&MyFourMuonMu3fChi2);

			X_One_Tree_->Branch("MyFourMuonMu4fNDF", &MyFourMuonMu4fNDF);
			X_One_Tree_->Branch("MyFourMuonMu4Idx",&MyFourMuonMu4Idx);
			X_One_Tree_->Branch("MyFourMuonMu4Px",&MyFourMuonMu4Px);
			X_One_Tree_->Branch("MyFourMuonMu4Py",&MyFourMuonMu4Py);
			X_One_Tree_->Branch("MyFourMuonMu4Pz",&MyFourMuonMu4Pz);
			X_One_Tree_->Branch("MyFourMuonMu4fChi2",&MyFourMuonMu4fChi2);


			//new mass constraint variables to be chekced by zhang
			X_One_Tree_->Branch("mymass1234JpsiZ",&mymass1234JpsiZ); 
			X_One_Tree_->Branch("mymass1324JpsiZ",&mymass1324JpsiZ); 
			X_One_Tree_->Branch("mymass1423JpsiZ",&mymass1423JpsiZ); 
			X_One_Tree_->Branch("myX1JpsiZChiProb",&myX1JpsiZChiProb); 
			X_One_Tree_->Branch("myX2JpsiZChiProb",&myX2JpsiZChiProb); 
            X_One_Tree_->Branch("myX3JpsiZChiProb",&myX3JpsiZChiProb);
            X_One_Tree_->Branch("myX4JpsiZChiProb",&myX4JpsiZChiProb);
            X_One_Tree_->Branch("myX5JpsiZChiProb",&myX5JpsiZChiProb);
            X_One_Tree_->Branch("myX6JpsiZChiProb",&myX6JpsiZChiProb);
			//new mass constraint variables
			//new mass constraint variables
            //added by hwen
            //JpsiZ
            X_One_Tree_->Branch("my4muVtxCL1234JpsiZ", &my4muVtxCL1234JpsiZ);
            X_One_Tree_->Branch("myX1Px1234JpsiZ", &myX1Px1234JpsiZ);
            X_One_Tree_->Branch("myX1Py1234JpsiZ", &myX1Py1234JpsiZ);
            X_One_Tree_->Branch("myX1Pz1234JpsiZ", &myX1Pz1234JpsiZ);
            X_One_Tree_->Branch("myX1M1234JpsiZ", &myX1M1234JpsiZ);
            X_One_Tree_->Branch("myX2Px1234JpsiZ", &myX2Px1234JpsiZ);
            X_One_Tree_->Branch("myX2Py1234JpsiZ", &myX2Py1234JpsiZ);
            X_One_Tree_->Branch("myX2Pz1234JpsiZ", &myX2Pz1234JpsiZ);
            X_One_Tree_->Branch("myX2M1234JpsiZ", &myX2M1234JpsiZ);
            X_One_Tree_->Branch("my4muVtxCL1324JpsiZ", &my4muVtxCL1324JpsiZ);
            X_One_Tree_->Branch("myX3Px1324JpsiZ", &myX3Px1324JpsiZ);
            X_One_Tree_->Branch("myX3Py1324JpsiZ", &myX3Py1324JpsiZ);
            X_One_Tree_->Branch("myX3Pz1324JpsiZ", &myX3Pz1324JpsiZ);
            X_One_Tree_->Branch("myX3M1324JpsiZ", &myX3M1324JpsiZ);
            X_One_Tree_->Branch("myX4Px1324JpsiZ", &myX4Px1324JpsiZ);
            X_One_Tree_->Branch("myX4Py1324JpsiZ", &myX4Py1324JpsiZ);
            X_One_Tree_->Branch("myX4Pz1324JpsiZ", &myX4Pz1324JpsiZ);
            X_One_Tree_->Branch("myX4M1324JpsiZ", &myX4M1324JpsiZ);
            X_One_Tree_->Branch("my4muVtxCL1423JpsiZ", &my4muVtxCL1423JpsiZ);
            X_One_Tree_->Branch("myX5Px1423JpsiZ", &myX5Px1423JpsiZ);
            X_One_Tree_->Branch("myX5Py1423JpsiZ", &myX5Py1423JpsiZ);
            X_One_Tree_->Branch("myX5Pz1423JpsiZ", &myX5Pz1423JpsiZ);
            X_One_Tree_->Branch("myX5M1423JpsiZ", &myX5M1423JpsiZ);
            X_One_Tree_->Branch("myX6Px1423JpsiZ", &myX6Px1423JpsiZ);
            X_One_Tree_->Branch("myX6Py1423JpsiZ", &myX6Py1423JpsiZ);
            X_One_Tree_->Branch("myX6Pz1423JpsiZ", &myX6Pz1423JpsiZ);
            X_One_Tree_->Branch("myX6M1423JpsiZ", &myX6M1423JpsiZ);


			if(doMC)
			{
				X_One_Tree_->Branch("nxJHUMC",&nxJHUMC);
				X_One_Tree_->Branch("JHUMC_xPdgId",&JHUMC_xPdgId);
				X_One_Tree_->Branch("JHUMCDau1PdgId",&JHUMCDau1PdgId);
				X_One_Tree_->Branch("JHUMCDau2PdgId",&JHUMCDau2PdgId);
				X_One_Tree_->Branch("JHUMC_xPx",&JHUMC_xPx);
				X_One_Tree_->Branch("JHUMC_xPy",&JHUMC_xPy);
				X_One_Tree_->Branch("JHUMC_xPz",&JHUMC_xPz);
				X_One_Tree_->Branch("JHUMC_xM",&JHUMC_xM);
				X_One_Tree_->Branch("JHUMC_xChg",&JHUMC_xChg);
				X_One_Tree_->Branch("JHUMC_Dau1muPx",&JHUMC_Dau1muPx);
				X_One_Tree_->Branch("JHUMC_Dau1muPy",&JHUMC_Dau1muPy);
				X_One_Tree_->Branch("JHUMC_Dau1muPz",&JHUMC_Dau1muPz);
				X_One_Tree_->Branch("JHUMC_Dau1muM",&JHUMC_Dau1muM);
				X_One_Tree_->Branch("JHUMC_Dau1muChg",&JHUMC_Dau1muChg);
				X_One_Tree_->Branch("JHUMC_Dau1muPdgId",&JHUMC_Dau1muPdgId);
				X_One_Tree_->Branch("JHUMC_Dau2muPx",&JHUMC_Dau2muPx);
				X_One_Tree_->Branch("JHUMC_Dau2muPy",&JHUMC_Dau2muPy);
				X_One_Tree_->Branch("JHUMC_Dau2muPz",&JHUMC_Dau2muPz);
				X_One_Tree_->Branch("JHUMC_Dau2muM",&JHUMC_Dau2muM);
				X_One_Tree_->Branch("JHUMC_Dau2muChg",&JHUMC_Dau2muChg);
				X_One_Tree_->Branch("JHUMC_Dau2muPdgId",&JHUMC_Dau2muPdgId); 
			}


		}                               // begin Job

		// ------------ method called once each job just after ending the event loop  ------------
		void MultiLepPAT::endJob() {
			std::cout << "\n[MultiLepPAT 4mu cutflow summary]\n"
			          << "  events all                         : " << gFourMuCutFlow.eventsAll << "\n"
			          << "  events with >=2 PAT muons          : " << gFourMuCutFlow.eventsPatMuon2 << "\n"
			          << "  events with >=4 PAT muons          : " << gFourMuCutFlow.eventsPatMuon4 << "\n"
			          << "  events passing CMS soft-muon req   : " << gFourMuCutFlow.eventsSoft << "\n"
			          << "  events passing tight-muon req      : " << gFourMuCutFlow.eventsTight << "\n"
			          << "  events entering 4mu loops          : " << gFourMuCutFlow.eventsGate << "\n"
			          << "  muon failures null track           : " << gFourMuCutFlow.muNullTrack << "\n"
			          << "  muon failures pT                   : " << gFourMuCutFlow.muPtFail << "\n"
			          << "  muon failures chi2                 : " << gFourMuCutFlow.muChiFail << "\n"
			          << "  muon failures dxy                  : " << gFourMuCutFlow.muDxyFail << "\n"
			          << "  muon failures dz                   : " << gFourMuCutFlow.muDzFail << "\n"
			          << "  muon failures pixel hits           : " << gFourMuCutFlow.muPixFail << "\n"
			          << "  muon failures strip hits           : " << gFourMuCutFlow.muStripFail << "\n"
			          << "  muon failures tracker/global type  : " << gFourMuCutFlow.muTypeFail << "\n"
			          << "  4mu combinations after muon cuts   : " << gFourMuCutFlow.fourMuRawComb << "\n"
			          << "  4mu combinations passing charge==0 : " << gFourMuCutFlow.fourMuChargePass << "\n"
			          << "  4mu vertex fits tried              : " << gFourMuCutFlow.fourMuVtxFitTried << "\n"
			          << "  4mu vertex fits valid              : " << gFourMuCutFlow.fourMuVtxFitValid << "\n"
			          << "  4mu vertex fits invalid            : " << gFourMuCutFlow.fourMuVtxFitInvalid << "\n"
			          << "  adaptive 4mu vertex fits tried     : " << gFourMuCutFlow.fourMuAdaptiveVtxFitTried << "\n"
			          << "  adaptive 4mu vertex fits valid     : " << gFourMuCutFlow.fourMuAdaptiveVtxFitValid << "\n"
			          << "  adaptive 4mu vertex fits invalid   : " << gFourMuCutFlow.fourMuAdaptiveVtxFitInvalid << "\n"
			          << "  adaptive 4mu vertex fit exceptions : " << gFourMuCutFlow.fourMuAdaptiveVtxFitException << "\n"
			          << "  failed 4mu vtx debug candidates    : " << gFourMuCutFlow.fourMuFailedDebugPrinted << "\n"
			          << "  4mu candidates stored              : " << gFourMuCutFlow.fourMuStored
			          << std::endl;
			X_One_Tree_->GetDirectory()->cd();
			X_One_Tree_->Write();
		}                               // endjob


		//define this as a plug-in
		DEFINE_FWK_MODULE(MultiLepPAT);
