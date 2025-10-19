# -------------------------------------------------------------------------------------------------------
# pahole.mk - Code analyzer parameters for the GNU pahole (Shows and manipulates data structure layout)
# -------------------------------------------------------------------------------------------------------

.if !defined(__${.PARSEDIR:tA}/${.PARSEFILE}__)
__${.PARSEDIR:tA}/${.PARSEFILE}__ = 1

PAHOLE=pahole
PAHOLE_FLAGS=--verbose

PRETTY_PAHOLE_ANALYZER ?= GNU pahole
PAHOLE_ANALYZER_VERSION != ${PAHOLE} --version 2>/dev/null | head -1

.macro execute-object-analyzer-pahole
	@if test -z "${CONFIG_MACHINE_CACHE_LINE_SIZE}"; then 																	\
		echo "pahole.mk: error: machine cache line size (CONFIG_MACHINE_CACHE_LINE_SIZE) is not defined!";		\
		exit 1; 																																\
	fi
	${Q}${PAHOLE} ${PAHOLE_FLAGS} -a -A -c ${CONFIG_MACHINE_CACHE_LINE_SIZE} $2 > $1/${2:T}.pahole_log 2>&1
.endmacro

.macro check-object-analyzer-pahole
.if "${:!${PAHOLE} --version > /dev/null 2>&1; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the GNU pahole utility ‘${PAHOLE}’ (manually set PAHOLE) ${MK_RST}
.endmacro

.if !empty(${PAHOLE_ANALYZER_VERSION})
OBJECT_ANALYZERS_LIST += pahole
ANALYSIS_FILES += *.pahole_log
.endif

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
