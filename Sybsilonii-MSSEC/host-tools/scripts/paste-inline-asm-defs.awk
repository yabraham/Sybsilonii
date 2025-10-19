#! /bin/sh
# paste_inline_asm_defs.awk
# Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
#
# Replace machine-specific subroutine call invocation sequence with
# the body of the called subroutine, i.e. inline the definition of
# the assembly sub-routine into the caller's body.
# This AWK script is a utility script for make and should not be
# started directly from the shell but rather by the Makefile.

function basename(filepath) {
	sub(".*/", "", filepath)
	return filepath
}

BEGIN {

	MODE=1
	IN_FUNC=0
	IN_TEXT=0

	SRCFILE=ARGV[2]
	DSTFILE=ARGV[1]

	if ( !SRCFILE )
		MODE=2

	if ( split(call_instructions,CALL_INSTRUCTIONS_TABLE, ",") <= 0 ) {
		print ARGV[0] ": ERROR: please pass the comma-separated parameter \"call_instructions\"." | "cat 1>&2"
		exit 1
	}

	for (ind in CALL_INSTRUCTIONS_TABLE) {
		gsub("[[:space:]]", "", CALL_INSTRUCTIONS_TABLE[ind])
		#print "call instruction " ind ": \"" CALL_INSTRUCTIONS_TABLE[ind] "\"."
	}
};

MODE == 1 && FILENAME == SRCFILE { # switch to the source file where the assembly routines should be inlined

	MODE=2
}

MODE == 1 && \
$0 ~ /^[[:space:]]*$/ { # skip empty lines

	next
}

MODE == 1 &&
$0 ~ /^[[:space:]]*\.text[[:space:]]*$/ { # .text

	IN_TEXT=1
	next
}
MODE == 1 && \
$0 ~ /^[[:space:]]*\.section[[:space:]][[:space:]]*\"?[[:space:]]*\.text\"?[[:space:]]*$/ { # .section ".text"

	IN_TEXT=1
	next
}

MODE == 1 && \
$0 ~ /^[[:space:]]*\.[[:alpha:]_][[:alnum:]_]*[[:space:]]*$/ {

	IN_TEXT=0
	next
}
MODE == 1 && \
$0 ~ /^[[:space:]]*\.section[[:space:]][[:space:]]*\"[[:space:]]*\.[[:alpha:]_][[:alnum:]_]*\"[[:space:]]*$/ {


	IN_TEXT=0
	next
}

IN_TEXT == 1 && MODE == 1 && \
$0 ~ /^[[:space:]]*PROC_ENTRY_INLINE[[:space:]]*\([[:space:]]*[[:alpha:]_][[:alnum:]_]*[[:space:]]*\)[[:space:]]*$/ { # start of a subroutine

	gsub("[[:space:]]", "", $0)
	split($0, a, "(")
	split(a[2], a, ")")
	FUNC_NAME=a[1]
	FUNC_LINE[FUNC_NAME]=NR
	IN_FUNC=1
	#print "\"" FUNC_NAME "\""
	next
}

IN_TEXT == 1 && MODE == 1 && \
$0 ~ /^[[:space:]]*END_PROC[[:space:]]*\([[:space:]]*[[:alpha:]_][[:alnum:]_]*[[:space:]]*\)[[:space:]]*$/ { # end of a subroutine

	IN_FUNC=0
	next
}

IN_TEXT == 1 && MODE == 1 { # reading the subroutine's (machine instructions) body

	if ( IN_FUNC == 1 ) {
		if ( length(FUNC_BODY[FUNC_NAME]) == 0 )
			FUNC_BODY[FUNC_NAME]=$0
		else
			FUNC_BODY[FUNC_NAME]=FUNC_BODY[FUNC_NAME] ORS $0
	}
}

MODE == 2 && $0 ~ /^[[:space:]]*[[:alpha:]][[:alnum:]]*[[:space:]][[:space:]]*[[:alpha:]_][[:alnum:]_]*[[:space:]]*$/ {

	split($0, a, "[[:space:]]")
	INSTRUCTION=a[2]

	RECOGNIZED_CALL_INSTRUCTION=0
	for (ind in CALL_INSTRUCTIONS_TABLE) {
		if ( INSTRUCTION == CALL_INSTRUCTIONS_TABLE[ind] ) {
			RECOGNIZED_CALL_INSTRUCTION=1
			break;
		}
	}

	if ( RECOGNIZED_CALL_INSTRUCTION ) {
		FUNC_NAME=a[3]
		if ( FUNC_BODY[FUNC_NAME] ) {
			gsub("[[:space:]]", " ", $0)
			sub("^[[:space:]]*", "", $0)
			print ""
			print "/* --- the call to subroutine `" FUNC_NAME "' (\"" $0 "\") was inlined ---"
			print " * --- (\"" FUNC_NAME "\" in file \"" basename(DSTFILE) "\" line " FUNC_LINE[FUNC_NAME] ") --- */"
			print FUNC_BODY[FUNC_NAME]
			print "/* --- end of inlined subroutine call to " FUNC_NAME "() --- */"
			print ""
			next
		}
	}

	print $0
	next
}

MODE == 2 { print $0 } # all other lines
