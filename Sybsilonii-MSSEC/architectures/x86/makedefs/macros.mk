.if !defined(BASEDIR) || "${BASEDIR}" == "" 			|| 	\
	 !defined(ARCH) || "${ARCH}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif

.macro generate-mpboot-file
.call print-prefix-line-file [MPBOOT],Generating x86 MP bootstrap binary - ${UNDERLINE}${FNCOLOR}${1:T}${GREEN} from${RST},$2
.call TOOLCHAIN_generate-mpboot-file $1,$2,$3,$4,$5,$6,$7,$8
.endmacro

.macro generate-mpboot-parameters-bin-file
.call print-prefix-line-file [MPBOOT],Generating x86 MP boot parameters binary - ${UNDERLINE}${FNCOLOR}${1:T}${GREEN} from${RST},$2
.call TOOLCHAIN_generate-mpboot-parameters-bin-file $1,$2,$3,$4,$5,$6,$7,$8
.endmacro
