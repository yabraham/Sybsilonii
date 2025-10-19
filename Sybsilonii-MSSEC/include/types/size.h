
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    size.h                                                                          **
 **  Description: Definition of the size_t data type for representing size values.                **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY YANIV ABRAHAM AND CONTRIBUTORS “AS IS” AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL YANIV ABRAHAM OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_SYS_TYPES_SIZE_H__ )
#define __SYBSILONII_SYS_TYPES_SIZE_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#ifndef __ARCH_HAS_SIZE_T__
#	if defined(ARCH_64BIT)
typedef unsigned long int size_t;	/* standard unsigned size */
typedef signed long int ssize_t;		/* standard signed size */
#	elif defined(ARCH_32BIT)
typedef unsigned int size_t;			/* standard unsigned size */
typedef signed int ssize_t;			/* standard signed size */
#	else
typedef unsigned long int size_t;	/* standard unsigned size */
typedef signed long int ssize_t;		/* standard signed size */
#	endif
#endif /* __ARCH_HAS_SIZE_T__ */
typedef unsigned long long int xsize_t;	/* extended unsigned */
typedef signed long long int xssize_t;		/* extended signed */

/*
 * International Electrotechnical Commission (IEC) ISO/IEC 80000 suffix
 * ------------------------------------------------------------------------------
 */
#define Size_1Kibi			    1'024
#define Size_2Kibi			    2'048
#define Size_4Kibi			    4'096
#define Size_8Kibi			    8'192
#define Size_16Kibi			   16'384
#define Size_32Kibi			   32'768
#define Size_64Kibi			   65'536
#define Size_128Kibi			  131'072
#define Size_256Kibi			  262'144
#define Size_512Kibi			  524'288
#define Size_1024Kibi		1'048'576
#define Size_2048Kibi		2'097'152
#define Size_4096Kibi		4'194'304
#define Size_8192Kibi		8'388'608
#define Size_1Mebi			Size_1024Kibi
#define Size_2Mebi			Size_2048Kibi
#define Size_4Mebi			Size_4096Kibi
#define Size_8Mebi			Size_8192Kibi
#define Size_16Mebi			   16'777'216
#define Size_32Mebi			   33'554'432
#define Size_64Mebi			   67'108'864
#define Size_128Mebi			  134'217'728
#define Size_256Mebi			  268'435'456
#define Size_512Mebi			  536'870'912
#define Size_1024Mebi		1'073'741'824
#define Size_2048Mebi		2'147'483'648
#define Size_4096Mebi		4'294'967'296
#define Size_8192Mebi		8'589'934'592
#define Size_1Gibi			Size_1024Mebi
#define Size_2Gibi			Size_2048Mebi
#define Size_4Gibi			Size_4096Mebi
#define Size_8Gibi			Size_8192Mebi
#define Size_16Gibi			   17'179'869'184
#define Size_32Gibi			   34'359'738'368
#define Size_64Gibi			   68'719'476'736
#define Size_128Gibi			  137'438'953'472
#define Size_256Gibi			  274'877'906'944
#define Size_512Gibi			  549'755'813'888
#define Size_1024Gibi		1'099'511'627'776
#define Size_2048Gibi		2'199'023'255'552
#define Size_4096Gibi		4'398'046'511'104
#define Size_8192Gibi		8'796'093'022'208
#define Size_1Tebi			Size_1024Gibi
#define Size_2Tebi			Size_2048Gibi
#define Size_4Tebi			Size_4096Gibi
#define Size_8Tebi			Size_8192Gibi
#define Size_16Tebi			   17'592'186'044'416
#define Size_32Tebi			   35'184'372'088'832
#define Size_64Tebi			   70'368'744'177'664
#define Size_128Tebi			  140'737'488'355'328
#define Size_256Tebi			  281'474'976'710'656
#define Size_512Tebi			  562'949'953'421'312
#define Size_1024Tebi		1'125'899'906'842'624
#define Size_2048Tebi		2'251'799'813'685'248
#define Size_4096Tebi		4'503'599'627'370'496
#define Size_8192Tebi		9'007'199'254'740'992
#define Size_1Pebi			Size_1024Tebi
#define Size_2Pebi			Size_2048Tebi
#define Size_4Pebi			Size_4096Tebi
#define Size_8Pebi			Size_8192Tebi
#define Size_16Pebi			   18'014'398'509'481'984
#define Size_32Pebi			   36'028'797'018'963'968
#define Size_64Pebi			   72'057'594'037'927'936
#define Size_128Pebi			  144'115'188'075'855'872
#define Size_256Pebi			  288'230'376'151'711'744
#define Size_512Pebi			  576'460'752'303'423'488
#define Size_1024Pebi		1'152'921'504'606'846'976
#define Size_2048Pebi		2'305'843'009'213'693'952
#define Size_4096Pebi		4'611'686'018'427'387'904
#define Size_8192Pebi		9'223'372'036'854'775'808
#define Size_1Exbi			Size_1024Pebi
#define Size_2Exbi			Size_2048Pebi
#define Size_4Exbi			Size_4192Pebi
#define Size_8Exbi			Size_8192Pebi

/*
 * International Electrotechnical Commission (IEC) ISO/IEC 80000 byte suffix
 * ------------------------------------------------------------------------------
 */
#define Size_1KiB				    1'024
#define Size_2KiB				    2'048
#define Size_4KiB				    4'096
#define Size_8KiB				    8'192
#define Size_16KiB			   16'384
#define Size_32KiB			   32'768
#define Size_64KiB			   65'536
#define Size_128KiB			  131'072
#define Size_256KiB			  262'144
#define Size_512KiB			  524'288
#define Size_1024KiB			1'048'576
#define Size_2048KiB			2'097'152
#define Size_4096KiB			4'194'304
#define Size_8192KiB			8'388'608
#define Size_1MiB				Size_1024KiB
#define Size_2MiB				Size_2048KiB
#define Size_4MiB				Size_4096KiB
#define Size_8MiB				Size_8192KiB
#define Size_16MiB			   16'777'216
#define Size_32MiB			   33'554'432
#define Size_64MiB			   67'108'864
#define Size_128MiB			  134'217'728
#define Size_256MiB			  268'435'456
#define Size_512MiB			  536'870'912
#define Size_1024MiB			1'073'741'824
#define Size_2048MiB			2'147'483'648
#define Size_4096MiB			4'294'967'296
#define Size_8192MiB			8'589'934'592
#define Size_1GiB				Size_1024MiB
#define Size_2GiB				Size_2048MiB
#define Size_4GiB				Size_4096MiB
#define Size_8GiB				Size_8192MiB
#define Size_16GiB			   17'179'869'184
#define Size_32GiB			   34'359'738'368
#define Size_64GiB			   68'719'476'736
#define Size_128GiB			  137'438'953'472
#define Size_256GiB			  274'877'906'944
#define Size_512GiB			  549'755'813'888
#define Size_1024GiB			1'099'511'627'776
#define Size_2048GiB			2'199'023'255'552
#define Size_4096GiB			4'398'046'511'104
#define Size_8192GiB			8'796'093'022'208
#define Size_1TiB				Size_1024GiB
#define Size_2TiB				Size_2048GiB
#define Size_4TiB				Size_4096GiB
#define Size_8TiB				Size_8192GiB
#define Size_16TiB			   17'592'186'044'416
#define Size_32TiB			   35'184'372'088'832
#define Size_64TiB			   70'368'744'177'664
#define Size_128TiB			  140'737'488'355'328
#define Size_256TiB			  281'474'976'710'656
#define Size_512TiB			  562'949'953'421'312
#define Size_1024TiB			1'125'899'906'842'624
#define Size_2048TiB			2'251'799'813'685'248
#define Size_4096TiB			4'503'599'627'370'496
#define Size_8192TiB			9'007'199'254'740'992
#define Size_1PiB				Size_1024TiB
#define Size_2PiB				Size_2048TiB
#define Size_4PiB				Size_4096TiB
#define Size_8PiB				Size_8192TiB
#define Size_16PiB			   18'014'398'509'481'984
#define Size_32PiB			   36'028'797'018'963'968
#define Size_64PiB			   72'057'594'037'927'936
#define Size_128PiB			  144'115'188'075'855'872
#define Size_256PiB			  288'230'376'151'711'744
#define Size_512PiB			  576'460'752'303'423'488
#define Size_1024PiB			1'152'921'504'606'846'976
#define Size_2048PiB			2'305'843'009'213'693'952
#define Size_4096PiB			4'611'686'018'427'387'904
#define Size_8192PiB			9'223'372'036'854'775'808
#define Size_1EiB				Size_1024PiB
#define Size_2EiB				Size_2048PiB
#define Size_4EiB				Size_4192PiB
#define Size_8EiB				Size_8192PiB

/*
 * International System of Units (SI) suffix
 * ------------------------------------------------------------------------------
 */
#define Size_1Kilo			    1'000
#define Size_2Kilo			    2'000
#define Size_4Kilo			    4'000
#define Size_8Kilo			    8'000
#define Size_16Kilo			   16'000
#define Size_32Kilo			   32'000
#define Size_64Kilo			   64'000
#define Size_128Kilo			  128'000
#define Size_256Kilo			  256'000
#define Size_512Kilo			  512'000
#define Size_1000Kilo		1'000'000
#define Size_2000Kilo		2'000'000
#define Size_4000Kilo		4'000'000
#define Size_8000Kilo		8'000'000
#define Size_1Mega			Size_1000Kilo
#define Size_2Mega			Size_2000Kilo
#define Size_4Mega			Size_4000Kilo
#define Size_8Mega			Size_8000Kilo
#define Size_10Mega			   10'000'000
#define Size_100Mega			  100'000'000
#define Size_1000Mega		1'000'000'000
#define Size_1Giga			Size_1000Mega
#define Size_10Giga			  10'000'000'000
#define Size_100Giga			 100'000'000'000
#define Size_1000Giga		1'000'000'000'000
#define Size_1Tera			Size_1000Giga
#define Size_10Tera			   10'000'000'000'000
#define Size_100Tera			  100'000'000'000'000
#define Size_1000Tera		1'000'000'000'000'000
#define Size_1Peta			Size_1000Tera
#define Size_10Peta			   10'000'000'000'000'000
#define Size_100Peta			  100'000'000'000'000'000
#define Size_1000Peta		1'000'000'000'000'000'000
#define Size_1Exa				Size_1000Peta
#define Size_10Exa			   10'000'000'000'000'000'000
#define Size_100Exa			  100'000'000'000'000'000'000
#define Size_1000Exa			1'000'000'000'000'000'000'000

/*
 * International System of Units (SI) byte suffix
 * ------------------------------------------------------------------------------
 */
#define Size_1Kilobyte			    1'000
#define Size_1KB					    1'000
#define Size_2Kilobyte			    2'000
#define Size_2KB					    2'000
#define Size_4Kilobyte			    4'000
#define Size_4KB					    4'000
#define Size_8Kilobyte			    8'000
#define Size_8KB					    8'000
#define Size_16Kilobyte			   16'000
#define Size_16KB					   16'000
#define Size_32Kilobyte			   32'000
#define Size_32KB					   32'000
#define Size_64Kilobyte			   64'000
#define Size_64KB					   64'000
#define Size_128Kilobyte		  128'000
#define Size_128KB				  128'000
#define Size_256Kilobyte		  256'000
#define Size_256KB				  256'000
#define Size_512Kilobyte		  512'000
#define Size_512KB				  512'000
#define Size_1000Kilobyte		1'000'000
#define Size_1000KB				1'000'000
#define Size_2000Kilobyte		2'000'000
#define Size_2000KB				2'000'000
#define Size_4000Kilobyte		4'000'000
#define Size_4000KB				4'000'000
#define Size_8000Kilobyte		8'000'000
#define Size_8000KB				8'000'000
#define Size_1Megabyte			Size_1000Kilobyte
#define Size_1MB					Size_1Megabyte
#define Size_2Megabyte			Size_2000Kilobyte
#define Size_2MB					Size_2Megabyte
#define Size_4Megabyte			Size_4000Kilobyte
#define Size_4MB					Size_4Megabyte
#define Size_8Megabyte			Size_8000Kilobyte
#define Size_8MB					Size_8Megabyte
#define Size_10Megabyte			10'000'000
#define Size_10MB					Size_10Megabyte
#define Size_100Megabyte		100'000'000
#define Size_100MB				Size_100Megabyte
#define Size_1000Megabyte		1'000'000'000
#define Size_1000MB				Size_1000Megabyte
#define Size_1Gigabyte			Size_1000Megabyte
#define Size_1GB					Size_1Gigabyte
#define Size_10Gigabyte			10'000'000'000
#define Size_10GB					Size_10Gigabyte
#define Size_100Gigabyte		100'000'000'000
#define Size_100GB				Size_100Gigabyte
#define Size_1000Gigabyte		1'000'000'000'000
#define Size_1000GB				Size_1000Gigabyte
#define Size_1Terabyte			Size_1000Gigabyte
#define Size_1TB					Size_1Terabyte
#define Size_10Terabyte			10'000'000'000'000
#define Size_10TB					Size_10Terabyte
#define Size_100Terabyte		100'000'000'000'000
#define Size_100TB				Size_100Terabyte
#define Size_1000Terabyte		1'000'000'000'000'000
#define Size_1000TB				Size_1000Terabyte
#define Size_1Petabyte			Size_1000Terabyte
#define Size_1PB					Size_1Petabyte
#define Size_10Petabyte			10'000'000'000'000'000
#define Size_10PB					Size_10Petabyte
#define Size_100Petabyte		100'000'000'000'000'000
#define Size_100PB				Size_100Petabyte
#define Size_1000Petabyte		1'000'000'000'000'000'000
#define Size_1000PB				Size_1000Petabyte
#define Size_1Exabyte			Size_1000Petabyte
#define Size_1EB					Size_1Exabyte
#define Size_10Exabyte			10'000'000'000'000'000'000
#define Size_10EB					Size_10Exabyte
#define Size_100Exabyte			100'000'000'000'000'000'000
#define Size_100EB				Size_100Exabyte
#define Size_1000Exabyte		1'000'000'000'000'000'000'000
#define Size_1000EB				Size_1000Exabyte

#define KiB	* Size_1KiB
#define MiB	* Size_1MiB
#define GiB	* Size_1GiB
#define TiB	* Size_1TiB
#define PiB	* Size_1PiB
#define EiB	* Size_1EiB

#define __str_Size_KiB	"KiB"	/* Kibibyte (1,024 bytes) */
#define __str_Size_MiB	"MiB"	/* Mebibyte (1,024^2 or 1,048,576 bytes) */
#define __str_Size_GiB	"GiB"	/* Gibibyte (1,024^3 or 1,073,741,824 bytes) */
#define __str_Size_TiB	"TiB"	/* Tebibyte (1,024^4 or 1,099,511,627,776 bytes) */
#define __str_Size_PiB	"PiB"	/* Pebibyte (1,024^5 or 1,125,899,906,842,624 bytes) */
#define __str_Size_EiB	"EiB"	/* Exbibyte (1,024^6 or 1,152,921,504,606,846,976 bytes) */

#define __str_Size_KB	"KB"	/* Kilobyte (1,000 bytes) */
#define __str_Size_MB	"MB"	/* Megabyte (1,000^2 or 10,00,000 bytes) */
#define __str_Size_GB	"GB"	/* Gigabyte (1,000^3 or 1,000,000,000 bytes) */
#define __str_Size_TB	"TB"	/* Terabyte (1,000^4 or 1,000,000,000,000 bytes) */
#define __str_Size_PB	"PB"	/* Petabyte (1,000^5 or 1,000,000,000,000,000 bytes) */
#define __str_Size_EB	"EB"	/* Exabyte  (1,000^6 or 1,000,000,000,000,000,000 bytes) */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_TYPES_SIZE_H__ */
