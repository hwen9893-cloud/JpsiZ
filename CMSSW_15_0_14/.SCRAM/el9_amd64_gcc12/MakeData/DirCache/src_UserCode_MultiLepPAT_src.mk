ifeq ($(strip $(UserCode/MultiLepPAT)),)
ALL_COMMONRULES += src_UserCode_MultiLepPAT_src
src_UserCode_MultiLepPAT_src_parent := UserCode/MultiLepPAT
src_UserCode_MultiLepPAT_src_INIT_FUNC := $$(eval $$(call CommonProductRules,src_UserCode_MultiLepPAT_src,src/UserCode/MultiLepPAT/src,LIBRARY))
UserCodeMultiLepPAT := self/UserCode/MultiLepPAT
UserCode/MultiLepPAT := UserCodeMultiLepPAT
UserCodeMultiLepPAT_files := $(patsubst src/UserCode/MultiLepPAT/src/%,%,$(wildcard $(foreach dir,src/UserCode/MultiLepPAT/src ,$(foreach ext,$(SRC_FILES_SUFFIXES),$(dir)/*.$(ext)))))
UserCodeMultiLepPAT_BuildFile    := $(WORKINGDIR)/cache/bf/src/UserCode/MultiLepPAT/src/BuildFile
UserCodeMultiLepPAT_LOC_USE := self   FWCore/Framework FWCore/PluginManager FWCore/ParameterSet root rootmath rootcore roofit clhep rootrflx DataFormats/Math DataFormats/CLHEP hepmc SimGeneral/HepPDTRecord DataFormats/HepMCCandidate DataFormats/Candidate DataFormats/EgammaReco DataFormats/MuonReco DataFormats/VertexReco DataFormats/TrackReco DataFormats/TrackingRecHit DataFormats/L1Trigger DataFormats/L1GlobalTrigger DataFormats/HLTReco DataFormats/Luminosity SimDataFormats/Vertex TrackingTools/PatternTools HLTrigger/HLTcore DataFormats/TrackerRecHit2D DataFormats/TrajectorySeed RecoTracker/TkTrackingRegions RecoVertex/KalmanVertexFit RecoVertex/AdaptiveVertexFit RecoVertex/VertexPrimitives RecoVertex/KinematicFit RecoVertex/KinematicFitPrimitives RecoVertex/PrimaryVertexProducer TrackingTools/Records TrackingTools/TransientTrack TrackingTools/IPTools PhysicsTools/PatUtils PhysicsTools/UtilAlgos PhysicsTools/Utilities RecoLuminosity/LumiProducer PhysicsTools/RecoUtils
UserCodeMultiLepPAT_PRE_INIT_FUNC += $$(eval $$(call edmPlugin,UserCodeMultiLepPAT,UserCodeMultiLepPAT,$(SCRAMSTORENAME_LIB),src/UserCode/MultiLepPAT/src))
UserCodeMultiLepPAT_PACKAGE := self/src/UserCode/MultiLepPAT/src
ALL_PRODS += UserCodeMultiLepPAT
UserCodeMultiLepPAT_CLASS := LIBRARY
UserCode/MultiLepPAT_forbigobj+=UserCodeMultiLepPAT
UserCodeMultiLepPAT_INIT_FUNC        += $$(eval $$(call Library,UserCodeMultiLepPAT,src/UserCode/MultiLepPAT/src,src_UserCode_MultiLepPAT_src,$(SCRAMSTORENAME_BIN),,$(SCRAMSTORENAME_LIB),$(SCRAMSTORENAME_LOGS),edm))
endif
