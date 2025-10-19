
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    tools/make/macro.c                                                              **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

/*-
 * Copyright © 2023-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS “AS IS” AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

/*
 * Handling of .macro/.endmacro in a makefile.
 *
 * For macros have the form:
 *
 *	.macro <macroname>
 *	# the body
 *	.endmacro
 *
 * When a .macro line is parsed, the following lines are copied to the body of
 * the macro, until the corresponding .endmacro line is reached.  In this
 * phase, the body is not yet evaluated.
 *
 * After reaching the .endmacro, the values from the .macro line are grouped
 * according to the number of variables.  For each such group, the unexpanded
 * body is scanned for variable expressions, and those that match the
 * variable names are replaced with expressions of the form ${:U...}.  After
 * that, the body is treated like a file from an .include directive.
 *
 * Interface:
 *	Macro_Eval	Evaluate the macro in the passed line.
 *
 *	For_Run		Run accumulated loop
 */

#include "make.h"

typedef struct Macro {
	const char	*	name;		/* The name of the macro */
	Buffer			body;		/* Unexpanded (i.e. unparsed) body of the macro */
} Macro;

static HashTable defined_macros;

/* See LK_MACRO_BODY. */
static void
skip_whitespace_or_line_continuation (const char **pp)
{
	const char *p = *pp;
	for (;;) {
		if (ch_isspace(*p))
			p++;
		else if (p[0] == '\\' && p[1] == '\n')
			p += 2;
		else
			break;
	}
	*pp = p;
}

void
Macro_Init (void)
{
	HashTable_Init(&defined_macros);
}
void
Macro_End (void)
{
	HashTable_Done(&defined_macros);
}

static Macro *
Macro_New (void)
{
	Macro *m = bmake_malloc(sizeof(*m));
	Buffer_Init(&m->body);
	return m;
}

void
Macro_Free (Macro *m)
{
	free((char*)m->name);
	Buffer_Done(&m->body);
	free(m);
}

char *
Macro_Details (const Macro *m)
{
#if 0
	size_t i, n;
	const char **params;
	Buffer buf;

	Buffer_Init(&buf);

	for (i = 0; i < n; i++) {
		if (i > 0)
			Buffer_AddStr(&buf, ", ");
		Buffer_AddStr(&buf, params[i]);
	}

	return Buffer_DoneData(&buf);
#endif
	return NULL;
}

static bool
IsValidInVarname (char c)
{
	return c != '$' && c != ':' && c != '\\' &&
			 c != '(' && c != '{' && c != ')' && c != '}';
}

static char*
ParseSingleParameter (const char** pp, Macro* m, GNode* scope)
{
	Buffer buffer;
	Buffer_Init(&buffer);

	const char* sp = *pp;
	const char* p = NULL;

	while ((p = strchr(sp, '$')) != NULL) {

		Buffer_AddRange(&buffer, sp, p);

		const char* start = p;
		const char* end = NULL;

		char startc = *++p;
		char endc = (startc == '{') ? '}' : ')';

		if (startc != '{' && startc != '(') {
			end = ++p;
		} else {
			int depth = 0;
			end = p;

			while (*end != '\0') {
				if (*end == startc)
					depth++;
				else if (*end == endc) {
					if (--depth <= 0)
						break;
				}
				end++;
			}
		}

		if (end == NULL || *end == '\0') {
			sp = strchr(sp, '\0');
			break;
		}

		const char* var = p = bmake_strsedup(start, end + 1);
		FString strval = Variable_Parse(&p, scope, VARE_EVAL_KEEP_UNDEF);

		Buffer_AddStr(&buffer, strval.str);

		FString_Done(&strval);
		free((char*)var);

		sp = end + 1;
	}

	*pp = sp;

	Buffer_AddStr(&buffer, sp);
	p = strdup(buffer.data);
	Buffer_Done(&buffer);

	return (char*) p;
}

static Buffer
ParseMacroParameters (Macro *m, const char **pp, GNode* scope, HashTable* vars)
{
	const char *p = *pp;
	char parameter[32];

	while (*p != '\0' && !ch_isspace(*p))
		p++;

	skip_whitespace_or_line_continuation(&p);

	int param_i = 0;

	while (*p != '\0') {

		const char* next = p;
		Buffer expanded_param;

		Buffer_Init(&expanded_param);

		param_i++;
		snprintf(parameter, sizeof(parameter), "%d", param_i);

		while (*next != ',' && *next != '\0')
			next++;

		char* value = "";

		if (next != p) {
			p = bmake_strsedup(p, next);
			value = ParseSingleParameter(&p, m, scope);
		}

		Variable_Set(scope, parameter, value);
		HashEntry *he = HashTable_CreateEntry(vars, parameter, NULL);
		HashEntry_Set(he, value);

		if (*next == '\0')
			break;

		p = next + 1;
	}

	*pp = p;
}

static Buffer
ParseMacroBody (Macro *m, const char **pp, GNode* scope, HashTable* vars)
{
	Buffer parsed_body, buffer;

	Buffer_Init(&parsed_body);
	Buffer_Init(&buffer);

	const char *p = *pp;

	p = m->body.data;
	assert (p != NULL);

	while (*p != '\0') {
		const char* next = strchr(p, '$');

		if (next == NULL) {
			Buffer_AddStr(&buffer, p);
			break;
		}

		Buffer_AddRange(&buffer, p, next);

		if (next > p && next[1] == '$') {
			Buffer_AddStr(&buffer, "$$");
			next++;
		} else {
			p = next + 1;
			if (*p != '\0' && (ch_isdigit(*p) || (((*p == '{' || *p == '(')) && ch_isdigit(*(p + 1))))) {
				char startc = *p;
				bool is_longvar = (startc == '{' || startc == '(');
				char endc = (startc == '{') ? '}' : ')';

				if (is_longvar)
					p++;

				while (*p != '\0' && ch_isdigit(*p))
					p++;

 				char* varname = bmake_strsedup(next + 1 + is_longvar, p);
				HashEntry *hentry = HashTable_FindEntry(vars, varname);
				const char* value = (hentry != NULL) ? HashEntry_Get(hentry) : NULL;

				if (value != NULL) {
					const char* end = strchr(value, '\0');
					bool isEscaped = false;

					if (*value == '\\' || *value == '$') {
						if (*value == '\\') {
							isEscaped = true;
							value++;
							if (*value == '$')
								value++;
						}
						if (!isEscaped) {
							if (is_longvar) {
								if (*p == ':')
									end--;
								else if (*p == endc)
									p++;
							}
						}

						Buffer_AddRange(&buffer, value, end);
					} else if (strchr(p, endc) != NULL) {
						int depth = 0;

						end = p;
						while (*end != '\0') {
							if (*end == startc)
								depth++;
							else if (*end == endc) {
								if (depth-- <= 0)
									break;
							}
							end++;
						}

						const char* var = NULL;
						const char* value = bmake_strsedup(next, end + 1);
						const char* after_value = value;

						if (is_longvar)
							p = end + 1;

						FString parsed_value = Variable_Parse(&after_value, scope, VARE_EVAL_KEEP_UNDEF);
						Buffer_AddStr(&buffer, parsed_value.str);
						FString_Done(&parsed_value);
					} else {
						Buffer_AddStr(&buffer, value);
					}
				} else {
					FString parsed_value = Variable_Parse(&next, scope, VARE_EVAL_KEEP_UNDEF);
					Buffer_AddStr(&buffer, parsed_value.str);
					FString_Done(&parsed_value);
					p = next;
				}

				free(varname);
				next = p - 1;
			} else {
				Buffer_AddByte(&buffer, *next);
			}
		}

		p = next + 1;
	}

	Buffer_AddStr(&parsed_body, buffer.data);
	Buffer_Done(&buffer);

	*pp = p;

	return parsed_body;
}

static bool
IsMacro (const char *p)
{
	return p[0] == 'm' && p[1] == 'a' && p[2] == 'c' &&
			 p[3] == 'r' && p[4] == 'o' && ch_isspace(p[5]);
}

static bool
IsEndmacro (const char *p)
{
	return  p[0] == '.' && strncmp(&p[1], "endmacro", 8) == 0 &&
			 (p[9] == '\0' || ch_isspace(p[9]));
}

/*
 * Evaluate the macro in the passed line. The line looks like this:
 *	.macro <macroname>
 *
 * Results:
 *	0	not a .macro directive
 *	1	found a .macro directive
 *	-1	erroneous .macro directive
 */
int
Macro_Eval (const char *line, Macro** out_m)
{
	const char *p;
	Macro *m;

	p = line + 1;		/* skip the '.' */
	skip_whitespace_or_line_continuation(&p);

	if (IsMacro(p)) {
		p += 5;

		m = Macro_New();

		if (m == NULL)
			return -1;

		SubstringWords words = Substring_Words(line, false);

		if (words.len == 0 || Substring_IsEmpty(words.words[1]))
			Parse_Error(PARSE_FATAL, "The .macro directive takes a string which is the name of the macro");

		m->name = bmake_strdup(Substring_Str(words.words[1]).str);

		SubstringWords_Free(words);

		HashEntry *hentry = HashTable_FindEntry(&defined_macros, m->name);

		if (hentry != NULL) {
#if !defined DISALLOW_MULTIPLE_MACRO_DEFINITIONS
			Macro_Free(HashEntry_Get(hentry));
#else /* defined DISALLOW_MULTIPLE_MACRO_DEFINITIONS */
			Parse_Error(PARSE_FATAL, "The .macro directive defines a macro ‘%s’ which is already defined", m->name);
			Macro_Free(m);
			return - 1;
#endif /* !DISALLOW_MULTIPLE_MACRO_DEFINITIONS */
		}

		HashTable_Set(&defined_macros, m->name, m);
		Variable_Set(SCOPE_GLOBAL, m->name, "defined");

		*out_m = m;

		return 1;
	} else if (IsEndmacro(p)) {
		Parse_Error(PARSE_FATAL, "macro-less .endmacro");
		return -1;
	}

	return 0;
}

/*
 * Add another line to the .macro that is being built up.
 * Returns false when the matching .endmacro is reached.
 */
bool
Macro_Addline (const char *line, Macro* m)
{
	assert (line != NULL);

	if (IsEndmacro(line))
		return false;

	Buffer_AddStr(&m->body, line);
	Buffer_AddByte(&m->body, '\n');

	return true;
}

/* Run the .macro, subtituting parameters with their arguments. */
void
Macro_Run (unsigned int headLineno, unsigned int bodyReadLines, const char* args)
{
	SubstringWords words = Substring_Words(args, false);
	HashEntry *hentry = HashTable_FindEntry(&defined_macros, words.words[0].start);

	if (hentry == NULL) {
		Parse_Error(PARSE_FATAL, "The .call directive try to invoke an undefined macro ‘%s’.",
						words.words[0].start);
		SubstringWords_Free(words);
		return;
	}

	SubstringWords_Free(words);

	Macro* m = HashEntry_Get(hentry);
	assert (m != NULL);

	GNode* macro_scope = GNode_New("macro");
	HashTable* macro_vars = bmake_malloc(sizeof(*macro_vars));
	HashTable_Init(macro_vars);

	ParseMacroParameters(m, &args, macro_scope, macro_vars);
	Buffer body = ParseMacroBody(m, &args, macro_scope, macro_vars);

	free(macro_vars);
	GNode_Free(macro_scope);

	FString makefile = Variable_Value(SCOPE_GLOBAL, ".PARSEFILE");
	size_t namelen = strlen(makefile.str) + sizeof(".macro ") + strlen(m->name) + 4;
	char* name = bmake_malloc(namelen);

	if (name != NULL)
		snprintf(name, namelen, "%s:macro %s", makefile.str, m->name);
	else
		name = (char *) m->name;

	FString_Done(&makefile);

	Parse_PushInput(name, headLineno, bodyReadLines, body, NULL);
	Parse_PushMacroInfo(name, m, headLineno, bodyReadLines);
}
