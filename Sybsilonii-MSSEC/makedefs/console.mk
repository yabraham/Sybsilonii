
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Makefile to be included by each subdirectory participating in the build process.             ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################
 ##                                                                                               ##
 ##   ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
 ##  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
 ##  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
 ##  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
 ##  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
 ##   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
 ##  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█
 ##                                                                                               ##
 ###################################################################################################

.if !defined(__${.PARSEDIR:tA}/${.PARSEFILE}__)
__${.PARSEDIR:tA}/${.PARSEFILE}__ = 1

COLOR ?= 1

.if defined(COLOR) && "${COLOR}" != "0" && "${COLOR}" != "n" && "${COLOR}" != "N"
RST=\33[0m
UNDERLINE=\33[0m\33[4m
BOLD=\33[1m
BLDUNDERLINE=\33[0m\33[4;1m
BLACK=\33[30m
BBLACK=\33[30;1m
WHITE=\33[37;0m
BWHITE=\33[37;1m
BLUE=\33[34m
LBLUE=\33[38;5;69m
DBLUE=\33[38;5;67m
BBLUE=$(BOLD)$(BLUE)
GREEN=\33[32m
LGREEN=\33[38;5;79m
BGREEN=${GREEN}${BOLD}
DGREEN=\33[38;5;71m
YELLOW=\33[33m
BYELLOW=$(BOLD)$(YELLOW)
RED=\33[31m
BRED=$(BOLD)$(RED)
MAGENTA=\33[35m
BRMAGENTA=\33[35;1m
BKG_BLACK=\33[40m
BKG_RED=\33[41m
BKG_GREEN=\33[42m
BKG_YELLOW=\33[43m
BKG_BLUE=\33[44m
BKG_MAGENTA=\33[45m
BKG_CYAN=\33[46m
BKG_WHITE=\33[47m
BKG_BR_BLACK=\33[40;1m
BKG_BR_RED=\33[41;1m
BKG_BR_GREEN=\33[42;1m
BKG_BR_YELLOW=\33[43;1m
BKG_BR_BLUE=\33[44;1m
BKG_BR_MAGENTA=\33[45;1m
BKG_BR_CYAN=\33[46;1m
BKG_BR_WHITE=\33[47;1m
.if !defined(NO_MK_COLORS) || ("${NO_MK_COLOR}" != "1" && "${NO_MK_COLOR}" != "y" && "${NO_MK_COLOR}" != "Y")
MK_RST=[0m
MK_ERR=[0m[1;1;41m
MK_INFO=[0m[1;1;33m
MK_INFO2=[0m[1;1;12m
MK_NOTICE=$(MK_INFO)
.endif # NO_MK_COLORS
.endif # ${COLOR}

FNCOLOR=${WHITE}

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
