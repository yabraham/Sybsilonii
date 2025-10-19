.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} The Makefile BASEDIR parameter must be defined to point to the base directory. ${MK_RST}
.endif
