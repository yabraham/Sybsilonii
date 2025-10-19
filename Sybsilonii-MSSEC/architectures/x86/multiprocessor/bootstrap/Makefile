.NOTPARALLEL:

BASEDIR = ${.CURDIR}/../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

locals: \
	realmode_objs						\
	${O}/mpboot.lds					\
	${O}/mptrampoline.elf			\
	${O}/mptrampoline.bin			\
	${O}/parameters.bin

.if "${ARCH_ISA}" == "x86_64" || "${ARCH_ISA}" == "x86-64"
parameters_object_file = parameters_x86_64.o
.elif "${ARCH_ISA}" == "x86_32" || "${ARCH_ISA}" == "x86-32" || "${ARCH_ISA}" == "i386"
parameters_object_file = parameters_i386.o
.else
.error ${MK_ERR} ERROR: The variable $$ARCH_ISA is not set properly (value is unrecognized). ${MK_RST}
.endif

.PHONY: realmode_objs
realmode_objs:
	-@mkdir -p ${O} > /dev/null 2>&1
	${Q}${.MAKE} ${.CMDLINEFLAGS} -fMakefile.realmode

mptrampoline.elf_objfiles = startup.o bootstrap.o trampoline.o
mptrampoline.elf_objfiles := ${mptrampoline.elf_objfiles:@v@${O}/${v}@}

${O}/mptrampoline.elf: ${mptrampoline.elf_objfiles} ${O}/${parameters_object_file} ${O}/mpboot.lds
.call link-objects-file-explicit ${mptrampoline.elf_objfiles},${.TARGET},${O}/mpboot.lds,,gen-map

${O}/mptrampoline.bin: ${O}/mptrampoline.elf
.call generate-mpboot-file ${.TARGET},${.OODATE}

${O}/parameters.bin: ${O}/${parameters_object_file}
.call generate-mpboot-parameters-bin-file ${.TARGET},${.OODATE}

${O}/mpboot.lds: mpboot.lds
.call preprocess-linker-script ${.OODATE},${.TARGET}
