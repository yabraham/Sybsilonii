# -----------------------------------------------------------------------------------------------
# icc.mk - Code analyzer parameters for the Intel C/C++ Compiler analyzing mechanisms
# -----------------------------------------------------------------------------------------------

.if !defined(__${.PARSEDIR:tA}/${.PARSEFILE}__)
__${.PARSEDIR:tA}/${.PARSEFILE}__ = 1

.if defined(TOOLCHAIN) && "${TOOLCHAIN}" == "icc"

ICC_ANALYZER=icc
ICC_ANALYZER_FLAGS=${CC_FLAGS}

PRETTY_ICC_ANALYZER ?= icc
ICC_ANALYZER_VERSION != ${ICC_ANALYZER} --version 2>/dev/null | head -1

.if defined(V) && "${V}" == "2"
ICC_ANALYZER_FLAGS += --verbose
.endif

.macro execute-analyzer-icc
	${Q}${ICC_ANALYZER} ${ICC_ANALYZER_FLAGS}-guide -guide-file=$1/${2:T}.icc_log $2 ${checker-redirect}
.endmacro

.macro check-analyzer-icc
.if "${:!${ICC_ANALYZER} --version > /dev/null 2>&1; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the GNU icc utility ‘${ICC_ANALYZER}’ (manually set ICC_ANALYZER) ${MK_RST}
.endif
.endmacro

.if !empty(${ICC_ANALYZER_VERSION})
ANALYZERS_LIST += icc
ANALYSIS_FILES += *.icc_log
.endif

.endif # (${TOOLCHAIAN},icc)

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
