
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Services Makefile                                                                            ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SUBDIRS = \
	apc																	\
	event-notification												\
	exception-dispatcher												\
	msgq																	\
	sunrpc:SERVICES_SUNRPC											\
	unix-pipes:SERVICES_UNIX_PIPES								\
	unix-domain-sockets:SERVICES_UNIX_DOMAIN_SOCKETS		\
	mailbox																\
	tracing

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"
