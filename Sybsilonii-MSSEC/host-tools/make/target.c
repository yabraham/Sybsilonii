
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    tools/make/target.c                                                             **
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
 * Copyright © 1988, 1989, 1990, 1993 The Regents of the University of California.
 * All rights reserved.
 *
 * This code is derived from software contributed to Berkeley by
 * Adam de Boor.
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
 * Copyright © 1989 by Berkeley Softworks
 * All rights reserved.
 *
 * This code is derived from software contributed to Berkeley by
 * Adam de Boor.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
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
 * Maintaining the targets and sources, which are both implemented as GNode.
 *
 * Interface:
 *	Target_Init	Initialize the module.
 *
 *	Target_End	Clean up the module.
 *
 *	Target_List	Return the list of all targets so far.
 *
 *	GNode_New	Create a new GNode with the given name, don't add it
 *					to allNodes.
 *
 *	Target_FindNode	Find the node, or return NULL.
 *
 *	Target_GetNode	Find the node, or create it.
 *
 *	Target_NewInternalNode Create an internal node.
 *
 *	Target_FindList	Given a list of names, find nodes for all
 *							of them, creating them as necessary.
 *
 *	Target_Propagate	Propagate information between related nodes.
 *							Should be called after the makefiles are parsed
 *							but before any action is taken.
 *
 * Debugging:
 *	Target_PrintGraph		Print out the entire graph, all variables and
 *								statistics for the directory cache.
 */

#include <time.h>

#include "make.h"
#include "directory.h"

/*	"@(#)targ.c	8.2 (Berkeley) 3/19/94"	*/
MAKE_RCSID("$NetBSD: targ.c,v 1.179 2022/12/06 00:12:44 rillig Exp $");

/*
 * All target nodes that appeared on the left-hand side of one of the
 * dependency operators ':', '::', '!'.
 */
static GNodeList allTargets = LST_INIT;
static HashTable allTargetsByName;
static GNodeList allNodes = LST_INIT;

void
Target_Init (void)
{
	HashTable_Init(&allTargetsByName);
}

void
Target_End (void)
{
	Target_Stats();
	List_Done(&allTargets);
	HashTable_Done(&allTargetsByName);
	List_DoneCall(&allNodes, GNode_Free);
}

void
Target_Stats (void)
{
	HashTable_DebugStats(&allTargetsByName, "targets");
}

/*
 * Return the list of all targets, which are all nodes that appear on the
 * left-hand side of a dependency declaration such as "target: source".
 * The returned list does not contain pure sources.
 */
GNodeList *
Target_List (void)
{
	return &allTargets;
}

/*
 * Create a new graph node, but don't register it anywhere.
 *
 * Graph nodes that occur on the left-hand side of a dependency line such
 * as "target: source" are called targets.  XXX: In some cases (like the
 * .ALLTARGETS variable), other nodes are called targets as well, even if
 * they never occur on the left-hand side of a dependency line.
 *
 * Typical names for graph nodes are:
 *	"src.c"				an ordinary file
 *	"clean"				a .PHONY target
 *	".END"				a special hook target
 *	"-lm"					a library
 *	"libm.a(sin.o)"	an archive member
 */
GNode *
GNode_New (const char *name)
{
	GNode* gn = bmake_malloc(sizeof(*gn));

	gn->name = bmake_strdup(name);
	gn->uname = NULL;
	gn->path = NULL;
	gn->type = name[0] == '-' && name[1] == 'l' ? OP_LIB : OP_NONE;

	memset(&gn->flags, 0, sizeof(gn->flags));

	gn->made = UNMADE;
	gn->unmade = 0;
	gn->mtime = 0;
	gn->youngestChild = NULL;

	List_Init(&gn->implicitParents);
	List_Init(&gn->parents);
	List_Init(&gn->children);
	List_Init(&gn->order_pred);
	List_Init(&gn->order_succ);
	List_Init(&gn->cohorts);

	gn->cohort_num[0] = '\0';
	gn->unmade_cohorts = 0;
	gn->centurion = NULL;
	gn->checked_seqno = 0;

	HashTable_Init(&gn->vars);
	List_Init(&gn->commands);

	gn->suffix = NULL;
	gn->fname = NULL;
	gn->lineno = 0;

#ifdef CLEANUP
	List_Append(&allNodes, gn);
#endif

	return gn;
}

void
GNode_Free (void *gnp)
{
	GNode *gn = gnp;

	free(gn->name);
	free(gn->uname);
	free(gn->path);

	/* Don't free gn->youngestChild since it is not owned by this node. */

	/*
	 * In the following lists, only free the list nodes, but not the
	 * GNodes in them since these are not owned by this node.
	 */
	List_Done(&gn->implicitParents);
	List_Done(&gn->parents);
	List_Done(&gn->children);
	List_Done(&gn->order_pred);
	List_Done(&gn->order_succ);
	List_Done(&gn->cohorts);

	/*
	 * Do not free the variables themselves, even though they are owned
	 * by this node.
	 *
	 * XXX: For the nodes that represent targets or sources (and not
	 * SCOPE_GLOBAL), it should be safe to free the variables as well,
	 * since each node manages the memory for all its variables itself.
	 *
	 * XXX: The GNodes that are only used as variable scopes (SCOPE_CMD,
	 * SCOPE_GLOBAL, SCOPE_INTERNAL) are not freed at all (see Variable_End,
	 * where they are not mentioned).  These may be freed if their
	 * variable values are indeed not used anywhere else (see Trace_Init
	 * for the only suspicious use).
	 */
	HashTable_Done(&gn->vars);

	/*
	 * Do not free the commands themselves, as they may be shared with
	 * other nodes.
	 */
	List_Done(&gn->commands);

	/*
	 * gn->suffix is not owned by this node.
	 *
	 * XXX: gn->suffix should be unreferenced here.  This requires a
	 * thorough check that the reference counting is done correctly in
	 * all places, otherwise a suffix might be freed too early.
	 */
	free(gn);
}

/* Get the existing global node, or return NULL. */
GNode *
Target_FindNode (const char *name)
{
	return HashTable_FindValue(&allTargetsByName, name);
}

/* Get the existing global node, or create it. */
GNode *
Target_GetNode (const char *name)
{
	bool isNew;
	HashEntry *he = HashTable_CreateEntry(&allTargetsByName, name, &isNew);

	if (!isNew)
		return HashEntry_Get(he);

	GNode *gn = Target_NewInternalNode(name);
	HashEntry_Set(he, gn);

	return gn;
}

/*
 * Create a node, register it in .ALLTARGETS but don't store it in the
 * table of global nodes.  This means it cannot be found by name.
 *
 * This is used for internal nodes, such as cohorts or .WAIT nodes.
 */
GNode *
Target_NewInternalNode (const char *name)
{
	GNode *gn = GNode_New(name);

	Global_Append(".ALLTARGETS", name);
	List_Append(&allTargets, gn);
	DEBUG1(TARG, "Adding \"%s\" to all targets.\n", gn->name);

	if (doing_depend)
		gn->flags.fromDepend = true;

	return gn;
}

/*
 * Return the .END node, which contains the commands to be run when
 * everything else has been made.
 */
GNode *
Target_GetEndNode (void)
{
	/*
	 * Save the node locally to avoid having to search for it all
	 * the time.
	 */
	static GNode *endNode = NULL;

	if (endNode == NULL) {
		endNode = Target_GetNode(".END");
		endNode->type = OP_SPECIAL;
	}

	return endNode;
}

/* Add the named nodes to the list, creating them as necessary. */
void
Target_FindList (GNodeList *gns, StringList *names)
{
	for (StringListNode* ln = names->first; ln != NULL; ln = ln->next) {
		const char *name = ln->datum;
		GNode *gn = Target_GetNode(name);
		List_Append(gns, gn);
	}
}

static void
PrintNodeNames (GNodeList *gnodes)
{
	for (GNodeListNode* ln = gnodes->first; ln != NULL; ln = ln->next) {
		GNode *gn = ln->datum;
		debug_printf(" %s%s", gn->name, gn->cohort_num);
	}
}

static void
PrintNodeNamesLine (const char *label, GNodeList *gnodes)
{
	if (List_IsEmpty(gnodes))
		return;

	debug_printf("# %s:", label);
	PrintNodeNames(gnodes);
	debug_printf("\n");
}

void
Target_PrintCmds (GNode *gn)
{
	for (StringListNode* ln = gn->commands.first; ln != NULL; ln = ln->next) {
		const char *cmd = ln->datum;
		debug_printf("\t%s\n", cmd);
	}
}

/*
 * Format a modification time in some reasonable way and return it.
 * The formatted time is placed in a static area, so it is overwritten
 * with each call.
 */
const char *
Target_FmtTime (time_t tm)
{
	static char buf[128];

	struct tm *parts = localtime(&tm);
	(void)strftime(buf, sizeof(buf), "%H:%M:%S %b %d, %Y", parts);

	return buf;
}

/* Print out a type field giving only those attributes the user can set. */
void
Target_PrintType (GNodeType type)
{
	static const struct {
		GNodeType bit;
		bool internal;
		const char name[10];
	} names[] = {
						{ OP_MEMBER,		true,		"MEMBER"		},
						{ OP_LIB,			true,		"LIB"			},
						{ OP_ARCHV,			true,		"ARCHV"		},
						{ OP_PHONY,			true,		"PHONY"		},
						{ OP_NOTMAIN,		false,	"NOTMAIN"	},
						{ OP_INVISIBLE,	false,	"INVISIBLE"	},
						{ OP_MADE,			true,		"MADE"		},
						{ OP_JOIN,			false,	"JOIN"		},
						{ OP_MAKE,			false,	"MAKE"		},
						{ OP_SILENT,		false,	"SILENT"		},
						{ OP_PRECIOUS,		false,	"PRECIOUS"	},
						{ OP_IGNORE,		false,	"IGNORE"		},
						{ OP_EXEC,			false,	"EXEC"		},
						{ OP_USE,			false,	"USE"			},
						{ OP_USEBEFORE,	false,	"USEBEFORE"	},
						{ OP_OPTIONAL,		false,	"OPTIONAL"	},
					};
	size_t i;

	for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
		if (type & names[i].bit) {
			if (names[i].internal)
				DEBUG1(TARG, " .%s", names[i].name);
			else
				debug_printf(" .%s", names[i].name);
		}
	}
}

const char *
GNodeMade_Name (GNodeMade made)
{
	switch (made) {
	case UNMADE:    return "unmade";
	case DEFERRED:  return "deferred";
	case REQUESTED: return "requested";
	case BEINGMADE: return "being made";
	case MADE:      return "made";
	case UPTODATE:  return "up-to-date";
	case ERROR:     return "error when made";
	case ABORTED:   return "aborted";
	default:        return "unknown enum_made value";
	}
}

static const char *
GNode_OpName (const GNode *gn)
{
	switch (gn->type & OP_OPMASK) {
	case OP_DEPENDS:		return ":";
	case OP_FORCE:			return "!";
	case OP_DOUBLEDEP:	return "::";
	}
	return "";
}

static bool
GNodeFlags_IsNone (GNodeFlags flags)
{
	return	 !flags.remake
	       && !flags.childMade
	       && !flags.force
	       && !flags.doneWait
	       && !flags.doneOrder
	       && !flags.fromDepend
	       && !flags.doneAllsrc
	       && !flags.cycle
	       && !flags.doneCycle;
}

/* Print the contents of a node. */
void
Target_PrintNode (GNode *gn, int pass)
{
	debug_printf("# %s%s", gn->name, gn->cohort_num);
	GNode_FprintDetails(opts.debug_file, ", ", gn, "\n");

	if (GNodeFlags_IsNone(gn->flags))
		return;

	if (!GNode_IsTarget(gn))
		return;

	debug_printf("#\n");
	if (gn == mainNode)
		debug_printf("# *** MAIN TARGET ***\n");

	if (pass >= 2) {
		if (gn->unmade > 0)
			debug_printf("# %d unmade children\n", gn->unmade);
		else
			debug_printf("# No unmade children\n");
		if (!(gn->type & (OP_JOIN | OP_USE | OP_USEBEFORE | OP_EXEC))) {
			if (gn->mtime != 0)
				debug_printf("# last modified %s: %s\n", Target_FmtTime(gn->mtime), GNodeMade_Name(gn->made));
			else if (gn->made != UNMADE)
				debug_printf("# nonexistent (maybe): %s\n", GNodeMade_Name(gn->made));
			else
				debug_printf("# unmade\n");
		}
		PrintNodeNamesLine("implicit parents", &gn->implicitParents);
	} else {
		if (gn->unmade != 0)
			debug_printf("# %d unmade children\n", gn->unmade);
	}

	PrintNodeNamesLine("parents", &gn->parents);
	PrintNodeNamesLine("order_pred", &gn->order_pred);
	PrintNodeNamesLine("order_succ", &gn->order_succ);

	debug_printf("%-16s%s", gn->name, GNode_OpName(gn));

	Target_PrintType(gn->type);
	PrintNodeNames(&gn->children);

	debug_printf("\n");
	Target_PrintCmds(gn);
	debug_printf("\n\n");

	if (gn->type & OP_DOUBLEDEP)
		Target_PrintNodes(&gn->cohorts, pass);
}

void
Target_PrintNodes (GNodeList *gnodes, int pass)
{
	for (GNodeListNode* ln = gnodes->first; ln != NULL; ln = ln->next)
		Target_PrintNode(ln->datum, pass);
}

static void
PrintOnlySources (void)
{
	for (GNodeListNode* ln = allTargets.first; ln != NULL; ln = ln->next) {
		GNode *gn = ln->datum;
		if (GNode_IsTarget(gn))
			continue;

		debug_printf("#\t%s [%s]", gn->name, GNode_Path(gn));
		Target_PrintType(gn->type);
		debug_printf("\n");
	}
}

/*
 * Input:
 *	pass	1 => before processing
 *			2 => after processing
 *			3 => after processing, an error occurred
 */
void
Target_PrintGraph (int pass)
{
	debug_printf("#*** Input graph:\n");

	Target_PrintNodes(&allTargets, pass);

	debug_printf("\n");
	debug_printf("\n");

	debug_printf("#\n");
	debug_printf("#   Files that are only sources:\n");
	PrintOnlySources();

	debug_printf("#*** Global Variables:\n");
	Variable_Dump(SCOPE_GLOBAL);

	debug_printf("#*** Command-line Variables:\n");
	Variable_Dump(SCOPE_CMDLINE);

	debug_printf("\n");
	Directory_PrintDirectories();
	debug_printf("\n");

	Suffix_PrintAll();
}

/*
 * Propagate some type information to cohort nodes (those from the '::'
 * dependency operator).
 *
 * Should be called after the makefiles are parsed but before any action is
 * taken.
 */
void
Target_Propagate (void)
{
	for (GNodeListNode *cln, *ln = allTargets.first; ln != NULL; ln = ln->next) {
		GNode *gn = ln->datum;
		GNodeType type = gn->type;

		if (!(type & OP_DOUBLEDEP))
			continue;

		for (cln = gn->cohorts.first; cln != NULL; cln = cln->next) {
			GNode *cohort = cln->datum;
			cohort->type |= type & (unsigned int)~OP_OPMASK;
		}
	}
}
