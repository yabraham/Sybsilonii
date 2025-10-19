# -----------------------------------------------------------------------------------------------
# cflow.mk - Code analyzer parameters for the GNU cflow (Analyze control flow in C source files)
# -----------------------------------------------------------------------------------------------

.if !defined(__${.PARSEDIR:tA}/${.PARSEFILE}__)
__${.PARSEDIR:tA}/${.PARSEFILE}__ = 1

CFLOW=cflow
CFLOW_FLAGS=

PRETTY_CFLOW_ANALYZER ?= GNU cflow
CFLOW_ANALYZER_VERSION != ${CFLOW} --version 2>/dev/null | head -1

.if defined(V) && "${V}" == "2"
CFLOW_FLAGS += --verbose
.endif

.macro execute-analyzer-cflow
	${Q}${CFLOW} ${CFLOW_FLAGS} $2 > $1/${2:T}.cflow_log 2>&1
.endmacro

.macro execute-callgrapher-cflow
	${Q}${CFLOW} ${CFLOW_FLAGS} -o $1/${2:T}.cflow_log 2>&1
.endmacro

.macro check-analyzer-cflow
.if "${:!${CFLOW} --version > /dev/null 2>&1; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the GNU cflow utility ‘${CFLOW}’ (manually set CFLOW) ${MK_RST}
.endif
.endmacro

.if !empty(${CFLOW_ANALYZER_VERSION})
ANALYZERS_LIST += cflow
CALLGRAPHERS_LIST += cflow
ANALYSIS_FILES += *.cflow_log
.endif

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
