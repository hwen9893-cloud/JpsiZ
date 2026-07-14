ifeq ($(strip $(PyUserCodeMultiLepPAT)),)
PyUserCodeMultiLepPAT := self/src/UserCode/MultiLepPAT/python
src_UserCode_MultiLepPAT_python_parent := src/UserCode/MultiLepPAT
ALL_PYTHON_DIRS += $(patsubst src/%,%,src/UserCode/MultiLepPAT/python)
PyUserCodeMultiLepPAT_files := $(patsubst src/UserCode/MultiLepPAT/python/%,%,$(wildcard $(foreach dir,src/UserCode/MultiLepPAT/python ,$(foreach ext,$(SRC_FILES_SUFFIXES),$(dir)/*.$(ext)))))
PyUserCodeMultiLepPAT_LOC_USE := self   
PyUserCodeMultiLepPAT_PACKAGE := self/src/UserCode/MultiLepPAT/python
ALL_PRODS += PyUserCodeMultiLepPAT
PyUserCodeMultiLepPAT_INIT_FUNC        += $$(eval $$(call PythonProduct,PyUserCodeMultiLepPAT,src/UserCode/MultiLepPAT/python,src_UserCode_MultiLepPAT_python))
else
$(eval $(call MultipleWarningMsg,PyUserCodeMultiLepPAT,src/UserCode/MultiLepPAT/python))
endif
ALL_COMMONRULES += src_UserCode_MultiLepPAT_python
src_UserCode_MultiLepPAT_python_INIT_FUNC += $$(eval $$(call CommonProductRules,src_UserCode_MultiLepPAT_python,src/UserCode/MultiLepPAT/python,PYTHON))
