
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Makefile to be included by each subdirectory participating in the build process.             ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################
 ##                                                                                               ##
 ##  ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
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

# aliases for the ARM targets

.if "$(ARCH)" == "arm"
.if "$(ARCH_ISA)" == ""
ARCH_ISA=arm32
.endif
.endif
.if "$(ARCH)" == "arm64"
ARCH=arm
ARCH_ISA=arm64
.endif
.if "$(ARCH)" == "arm32"
ARCH=arm
ARCH_ISA=arm32
.endif
.if "$(ARCH)" == "ARM"
ARCH=arm
ARCH_ISA=arm32
.endif
.if "$(ARCH)" == "ARM64"
ARCH=arm
ARCH_ISA=arm64
.endif
.if "$(ARCH)" == "ARM32"
ARCH=arm
ARCH_ISA=arm32
.endif

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
