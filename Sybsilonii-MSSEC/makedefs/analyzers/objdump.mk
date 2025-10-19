# -------------------------------------------------------------------------------------------------------
# objdump.mk - Code analyzer parameters for the GNU objdump (display information about an object file)
# -------------------------------------------------------------------------------------------------------

.if !defined(__${.PARSEDIR:tA}/${.PARSEFILE}__)
__${.PARSEDIR:tA}/${.PARSEFILE}__ = 1

OBJDUMP ?= ${O_BASE}/host-tools/binutils/elfdump/elfdump
OBJDUMP_FLAGS=-wx

PRETTY_OBJDUMP_ANALYZER = GNU objdump
OBJDUMP_ANALYZER_VERSION != ${OBJDUMP} --version 2>/dev/null | head -1

.macro execute-object-analyzer-objdump
	${Q}${OBJDUMP} ${OBJDUMP_FLAGS} $2 > $1/${2:T}.objdump_log ${verbose-stderr-redirect}
.endmacro

.macro check-object-analyzer-objdump
.if "${:!${OBJDUMP} --version > /dev/null 2>&1; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the GNU objdump utility ‘${OBJDUMP}’ (manually set OBJDUMP) ${MK_RST}
.endmacro

.if !empty(${OBJDUMP_ANALYZER_VERSION})
OBJECT_ANALYZERS_LIST += objdump
ANALYSIS_FILES += *.objdump_log
OBJDUMP_FLAGS=-a
.endif

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
