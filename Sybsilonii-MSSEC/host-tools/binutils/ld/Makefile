HOST_SRCS = \
	amd64.c						\
	i386.c						\
	ld_arch.c					\
	ld_dynamic.c				\
	ld_ehframe.c				\
	ld_error.c 					\
	ld_exp.c						\
	ld_file.c					\
	ld_hash.c					\
	ld_input.c					\
	ld_layout.c					\
	ld_main.c 					\
	ld_options.c				\
	ld_output.c					\
	ld_path.c					\
	ld_reloc.c					\
	ld_script.c					\
	ld_strtab.c					\
	ld_symbols.c				\
	ld_symver.c					\
	mips.c						\
		\
	ld_script_parser.y		\
	ld_script_lexer.l			\
		\
	${O}/amd64_script.c				\
	${O}/i386_script.c				\
	${O}/littlemips_script.c		\
	${O}/bigmips_script.c

HOST_BINS = ld

BASEDIR = ${.CURDIR}/../../..
.include "${.CURDIR}/../makedefs/prog.mk"

HOST_YFLAGS = -d

${O}/ld_script_lexer.c: ${O}/ld_script_parser.c

${O}/amd64_script.c: ld_script.awk amd64_script.ld
	${Q}${awk} -f ld_script.awk amd64_script.ld > ${O}/amd64_script.c

${O}/i386_script.c: ld_script.awk i386_script.ld
	${Q}${awk} -f ld_script.awk i386_script.ld > ${O}/i386_script.c

${O}/littlemips_script.c: ld_script.awk littlemips_script.ld
	${Q}${awk} -f ld_script.awk littlemips_script.ld > ${O}/littlemips_script.c

${O}/bigmips_script.c: ld_script.awk bigmips_script.ld
	${Q}${awk} -f ld_script.awk bigmips_script.ld > ${O}/bigmips_script.c
