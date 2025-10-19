
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pci_vendor_ids.h                                                                **
 **  Description: This is the header file for PCI/PCI-X and PCIe vendor IDs as defined by the     **
 **               PCI-SIG.                                                                        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **    PCI Express (PCIe) is a high-speed, serial computer bus invented originally by Intel®. The **
 ** standard itself is now designed by the PCI-SIG organization to replace legacy parallel PCI    **
 ** architecture. It operates on a point-to-point topology, where each device connects directly   **
 ** to the host through dedicated lanes.                                                          **
 ** The electrical specifications, including voltage levels, impedance, and timing margins, are   **
 ** defined by PCI-SIG to guarantee interoperability across platforms. Each lane consists of a    **
 ** pair of differential signaling paths, allowing simultaneous two-way communication at extreme- **
 ** -ly high speeds.                                                                              **
 **    PCI Express is engineered as a layered, high-speed serial interface that tightly integrat- **
 ** -es both hardware and software elements to enable efficient communication between a host sys- **
 *  -tem and peripheral devices. From a software perspective, PCIe maintains compatibility with   **
 ** legacy PCI programming models while introducing advanced features through its configuration   **
 ** and protocol layers. The transaction layer handles packet generation for memory, I/O, and co- **
 ** -nfiguration accesses, while the data link layer ensures reliable delivery using CRC checks   **
 ** and acknowledgment protocols. Software interacts with PCIe devices via memory-mapped I/O and  **
 ** standardized configuration space registers, enabling enumeration, resource allocation, and    **
 ** interrupt management. Extended capabilities such as MSI/MSI-X, Advanced Error Reporting (AER) **
 ** and Scalable I/O Virtualization (SIOV) enhance software control and flexibility of PCIe.      **
 **   Modern implementations scale from x1 to x16 lanes, with PCIe 6.0 offering up to 64 GT/s and **
 ** PCIe 7.0 pushing boundaries to 128 GT/s. Data is transmitted in packets through a layered pr- **
 ** -otocol stack, with distinct transaction, data link, and physical layers that handle routing, **
 ** reliability, and electrical signaling, respectively.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the PCI SIG specifications.                                                **
 **  The specifications and other documents are accessible to members at https://pcisig.com/      **
 **                                                                                               **
 **  The PCI Express (PCIe) specifications developed by the PCI Special Interest Group (PCI-SIG)  **
 **  define the architecture, protocols, electrical characteristics, and programming interfaces   **
 **  required for designing interoperable PCIe devices and systems.                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*	$NetBSD: pcidevs.h,v 1.1199 2014/10/30 10:51:34 nonaka Exp $	*/

/*-
 * Copyright © 1995, 1996 Christopher G. Demetriou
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
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *      This product includes software developed by Christopher G. Demetriou
 *	for the NetBSD Project.
 * 4. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR “AS IS” AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * NOTE: a fairly complete list of PCI codes can be found at:
 *	http://www.pcidatabase.com/
 * (but it doesn't always seem to match vendor documentation)
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_PCI_VENDOR_IDS_H__ )
#define __SYBSILONII_PCI_VENDOR_IDS_H__ __FILE__

#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/*
 * List of known PCI vendors
 * ---------------------------------------------------------------------------------------
 */

#define PCI_VENDOR_PEAK					0x001c		/* Peak System Technik */
#define PCI_VENDOR_MARTINMARIETTA	0x003d		/* Martin-Marietta */
#define PCI_VENDOR_HAUPPAUGE			0x0070		/* Hauppauge Computer Works */
#define PCI_VENDOR_DYNALINK			0x0675		/* Dynalink */
#define PCI_VENDOR_COMPAQ				0x0e11		/* Compaq */
#define PCI_VENDOR_SYMBIOS				0x1000		/* Symbios Logic */
#define PCI_VENDOR_ATI					0x1002		/* ATI Technologies */
#define PCI_VENDOR_ULSI					0x1003		/* ULSI Systems */
#define PCI_VENDOR_VLSI					0x1004		/* VLSI Technology */
#define PCI_VENDOR_AVANCE				0x1005		/* Avance Logic */
#define PCI_VENDOR_REPLY				0x1006		/* Reply Group */
#define PCI_VENDOR_NETFRAME			0x1007		/* NetFrame Systems */
#define PCI_VENDOR_EPSON				0x1008		/* Epson */
#define PCI_VENDOR_PHOENIX				0x100a		/* Phoenix Technologies */
#define PCI_VENDOR_NS					0x100b		/* National Semiconductor */
#define PCI_VENDOR_TSENG				0x100c		/* Tseng Labs */
#define PCI_VENDOR_AST					0x100d		/* AST Research */
#define PCI_VENDOR_WEITEK				0x100e		/* Weitek */
#define PCI_VENDOR_VIDEOLOGIC			0x1010		/* Video Logic */
#define PCI_VENDOR_DEC					0x1011		/* Digital Equipment */
#define PCI_VENDOR_MICRONICS			0x1012		/* Micronics Computers */
#define PCI_VENDOR_CIRRUS				0x1013		/* Cirrus Logic */
#define PCI_VENDOR_IBM					0x1014		/* IBM */
#define PCI_VENDOR_LSIL					0x1015		/* LSI Logic of Canada */
#define PCI_VENDOR_ICLPERSONAL		0x1016		/* ICL Personal Systems */
#define PCI_VENDOR_SPEA					0x1017		/* SPEA Software */
#define PCI_VENDOR_UNISYS				0x1018		/* Unisys Systems */
#define PCI_VENDOR_ELITEGROUP			0x1019		/* Elitegroup Computer Systems */
#define PCI_VENDOR_NCR					0x101a		/* AT&T Global Information Systems */
#define PCI_VENDOR_VITESSE				0x101b		/* Vitesse Semiconductor */
#define PCI_VENDOR_WD					0x101c		/* Western Digital */
#define PCI_VENDOR_AMI					0x101e		/* American Megatrends */
#define PCI_VENDOR_PICTURETEL			0x101f		/* PictureTel */
#define PCI_VENDOR_HITACHICOMP		0x1020		/* Hitachi Computer Products */
#define PCI_VENDOR_OKI					0x1021		/* OKI Electric Industry */
#define PCI_VENDOR_AMD					0x1022		/* AMD */
#define PCI_VENDOR_TRIDENT				0x1023		/* Trident Microsystems */
#define PCI_VENDOR_ZENITH				0x1024		/* Zenith Data Systems */
#define PCI_VENDOR_ACER					0x1025		/* Acer */
#define PCI_VENDOR_DELL					0x1028		/* Dell Computer */
#define PCI_VENDOR_SNI					0x1029		/* Siemens Nixdorf AG */
#define PCI_VENDOR_LSILOGIC			0x102a		/* LSI Logic, Headland div. */
#define PCI_VENDOR_MATROX				0x102b		/* Matrox */
#define PCI_VENDOR_CHIPS				0x102c		/* Chips and Technologies */
#define PCI_VENDOR_WYSE					0x102d		/* WYSE Technology */
#define PCI_VENDOR_OLIVETTI			0x102e		/* Olivetti Advanced Technology */
#define PCI_VENDOR_TOSHIBA				0x102f		/* Toshiba America */
#define PCI_VENDOR_TMCRESEARCH		0x1030		/* TMC Research */
#define PCI_VENDOR_MIRO					0x1031		/* Miro Computer Products */
#define PCI_VENDOR_COMPAQ2				0x1032		/* Compaq (2nd PCI Vendor ID) */
#define PCI_VENDOR_NEC					0x1033		/* NEC */
#define PCI_VENDOR_BURNDY				0x1034		/* Burndy */
#define PCI_VENDOR_COMPCOMM			0x1035		/* Comp. & Comm. Research Lab */
#define PCI_VENDOR_FUTUREDOMAIN		0x1036		/* Future Domain */
#define PCI_VENDOR_HITACHIMICRO		0x1037		/* Hitach Microsystems */
#define PCI_VENDOR_AMP					0x1038		/* AMP */
#define PCI_VENDOR_SIS					0x1039		/* Silicon Integrated System */
#define PCI_VENDOR_SEIKOEPSON			0x103a		/* Seiko Epson */
#define PCI_VENDOR_TATUNGAMERICA		0x103b		/* Tatung of America */
#define PCI_VENDOR_HP					0x103c		/* Hewlett-Packard */
#define PCI_VENDOR_SOLLIDAY			0x103e		/* Solliday Engineering */
#define PCI_VENDOR_LOGICMODELLING	0x103f		/* Logic Modeling */
#define PCI_VENDOR_KPC					0x1040		/* Kubota Pacific */
#define PCI_VENDOR_COMPUTREND			0x1041		/* Computrend */
#define PCI_VENDOR_PCTECH				0x1042		/* PC Technology */
#define PCI_VENDOR_ASUSTEK				0x1043		/* Asustek Computer */
#define PCI_VENDOR_DPT					0x1044		/* Distributed Processing Technology */
#define PCI_VENDOR_OPTI					0x1045		/* Opti */
#define PCI_VENDOR_IPCCORP				0x1046		/* IPC */
#define PCI_VENDOR_GENOA				0x1047		/* Genoa Systems */
#define PCI_VENDOR_ELSA					0x1048		/* Elsa */
#define PCI_VENDOR_FOUNTAINTECH		0x1049		/* Fountain Technology */
#define PCI_VENDOR_SGSTHOMSON			0x104a		/* SGS-Thomson Microelectronics */
#define PCI_VENDOR_BUSLOGIC			0x104b		/* BusLogic */
#define PCI_VENDOR_TI					0x104c		/* Texas Instruments */
#define PCI_VENDOR_SONY					0x104d		/* Sony */
#define PCI_VENDOR_OAKTECH				0x104e		/* Oak Technology */
#define PCI_VENDOR_COTIME				0x104f		/* Co-time Computer */
#define PCI_VENDOR_WINBOND				0x1050		/* Winbond Electronics */
#define PCI_VENDOR_ANIGMA				0x1051		/* Anigma */
#define PCI_VENDOR_YOUNGMICRO			0x1052		/* Young Micro Systems */
#define PCI_VENDOR_HITACHI				0x1054		/* Hitachi */
#define PCI_VENDOR_EFARMICRO			0x1055		/* Efar Microsystems */
#define PCI_VENDOR_ICL					0x1056		/* ICL */
#define PCI_VENDOR_MOT					0x1057		/* Motorola */
#define PCI_VENDOR_ETR					0x1058		/* Electronics & Telec. RSH */
#define PCI_VENDOR_TEKNOR				0x1059		/* Teknor Microsystems */
#define PCI_VENDOR_PROMISE				0x105a		/* Promise Technology */
#define PCI_VENDOR_FOXCONN				0x105b		/* Foxconn International */
#define PCI_VENDOR_WIPRO				0x105c		/* Wipro Infotech */
#define PCI_VENDOR_NUMBER9				0x105d		/* Number 9 Computer Company */
#define PCI_VENDOR_VTECH				0x105e		/* Vtech Computers */
#define PCI_VENDOR_INFOTRONIC			0x105f		/* Infotronic America */
#define PCI_VENDOR_UMC					0x1060		/* United Microelectronics */
#define PCI_VENDOR_ITT					0x1061		/* I. T. T. */
#define PCI_VENDOR_MASPAR				0x1062		/* MasPar Computer */
#define PCI_VENDOR_OCEANOA				0x1063		/* Ocean Office Automation */
#define PCI_VENDOR_ALCATEL				0x1064		/* Alcatel CIT */
#define PCI_VENDOR_TEXASMICRO			0x1065		/* Texas Microsystems */
#define PCI_VENDOR_PICOPOWER			0x1066		/* Picopower Technology */
#define PCI_VENDOR_MITSUBISHI			0x1067		/* Mitsubishi Electronics */
#define PCI_VENDOR_DIVERSIFIED		0x1068		/* Diversified Technology */
#define PCI_VENDOR_MYLEX				0x1069		/* Mylex */
#define PCI_VENDOR_ATEN					0x106a		/* Aten Research */
#define PCI_VENDOR_APPLE				0x106b		/* Apple Computer */
#define PCI_VENDOR_HYUNDAI				0x106c		/* Hyundai Electronics America */
#define PCI_VENDOR_SEQUENT				0x106d		/* Sequent */
#define PCI_VENDOR_DFI					0x106e		/* DFI */
#define PCI_VENDOR_CITYGATE			0x106f		/* City Gate Development */
#define PCI_VENDOR_DAEWOO				0x1070		/* Daewoo Telecom */
#define PCI_VENDOR_MITAC				0x1071		/* Mitac */
#define PCI_VENDOR_GIT					0x1072		/* GIT */
#define PCI_VENDOR_YAMAHA				0x1073		/* Yamaha */
#define PCI_VENDOR_NEXGEN				0x1074		/* NexGen Microsystems */
#define PCI_VENDOR_AIR					0x1075		/* Advanced Integration Research */
#define PCI_VENDOR_CHAINTECH			0x1076		/* Chaintech Computer */
#define PCI_VENDOR_QLOGIC				0x1077		/* QLogic */
#define PCI_VENDOR_CYRIX				0x1078		/* Cyrix */
#define PCI_VENDOR_IBUS					0x1079		/* I-Bus */
#define PCI_VENDOR_NETWORTH			0x107a		/* NetWorth */
#define PCI_VENDOR_GATEWAY				0x107b		/* Gateway 2000 */
#define PCI_VENDOR_GOLDSTAR			0x107c		/* Goldstar */
#define PCI_VENDOR_LEADTEK				0x107d		/* LeadTek Research */
#define PCI_VENDOR_INTERPHASE			0x107e		/* Interphase */
#define PCI_VENDOR_DATATECH			0x107f		/* Data Technology */
#define PCI_VENDOR_CONTAQ				0x1080		/* Contaq Microsystems */
#define PCI_VENDOR_SUPERMAC			0x1081		/* Supermac Technology */
#define PCI_VENDOR_EFA					0x1082		/* EFA of America */
#define PCI_VENDOR_FOREX				0x1083		/* Forex Computer */
#define PCI_VENDOR_PARADOR				0x1084		/* Parador */
#define PCI_VENDOR_TULIP				0x1085		/* Tulip Computers */
#define PCI_VENDOR_JBOND				0x1086		/* J. Bond Computer Systems */
#define PCI_VENDOR_CACHECOMP			0x1087		/* Cache Computer */
#define PCI_VENDOR_MICROCOMP			0x1088		/* Microcomputer Systems */
#define PCI_VENDOR_DG					0x1089		/* Data General */
#define PCI_VENDOR_BIT3					0x108a		/* Bit3 Computer */
#define PCI_VENDOR_ELONEX				0x108c		/* Elonex PLC c/o Oakleigh Systems */
#define PCI_VENDOR_OLICOM				0x108d		/* Olicom */
#define PCI_VENDOR_SUN					0x108e		/* Sun Microsystems */
#define PCI_VENDOR_SYSTEMSOFT			0x108f		/* Systemsoft */
#define PCI_VENDOR_ENCORE				0x1090		/* Encore Computer */
#define PCI_VENDOR_INTERGRAPH			0x1091		/* Intergraph */
#define PCI_VENDOR_DIAMOND				0x1092		/* Diamond Computer Systems */
#define PCI_VENDOR_NATIONALINST		0x1093		/* National Instruments */
#define PCI_VENDOR_FICOMP				0x1094		/* First Int'l Computers */
#define PCI_VENDOR_CMDTECH				0x1095		/* CMD Technology */
#define PCI_VENDOR_ALACRON				0x1096		/* Alacron */
#define PCI_VENDOR_APPIAN				0x1097		/* Appian Technology */
#define PCI_VENDOR_QUANTUMDESIGNS	0x1098		/* Quantum Designs */
#define PCI_VENDOR_SAMSUNGELEC		0x1099		/* Samsung Electronics */
#define PCI_VENDOR_PACKARDBELL		0x109a		/* Packard Bell */
#define PCI_VENDOR_GEMLIGHT			0x109b		/* Gemlight Computer */
#define PCI_VENDOR_MEGACHIPS			0x109c		/* Megachips */
#define PCI_VENDOR_ZIDA					0x109d		/* Zida Technologies */
#define PCI_VENDOR_BROOKTREE			0x109e		/* Brooktree */
#define PCI_VENDOR_TRIGEM				0x109f		/* Trigem Computer */
#define PCI_VENDOR_MEIDENSHA			0x10a0		/* Meidensha */
#define PCI_VENDOR_JUKO					0x10a1		/* Juko Electronics */
#define PCI_VENDOR_QUANTUM				0x10a2		/* Quantum */
#define PCI_VENDOR_EVEREX				0x10a3		/* Everex Systems */
#define PCI_VENDOR_GLOBE				0x10a4		/* Globe Manufacturing Sales */
#define PCI_VENDOR_RACAL				0x10a5		/* Racal Interlan */
#define PCI_VENDOR_INFORMTECH			0x10a6		/* Informtech Industrial */
#define PCI_VENDOR_BENCHMARQ			0x10a7		/* Benchmarq Microelectronics */
#define PCI_VENDOR_SIERRA				0x10a8		/* Sierra Semiconductor */
#define PCI_VENDOR_SGI					0x10a9		/* Silicon Graphics */
#define PCI_VENDOR_ACC					0x10aa		/* ACC Microelectronics */
#define PCI_VENDOR_DIGICOM				0x10ab		/* Digicom */
#define PCI_VENDOR_HONEYWELL			0x10ac		/* Honeywell IASD */
#define PCI_VENDOR_SYMPHONY			0x10ad		/* Symphony Labs */
#define PCI_VENDOR_CORNERSTONE		0x10ae		/* Cornerstone Technology */
#define PCI_VENDOR_MICROCOMPSON		0x10af		/* Micro Computer Sysytems (M) SON */
#define PCI_VENDOR_CARDEXPER			0x10b0		/* CardExpert Technology */
#define PCI_VENDOR_CABLETRON			0x10b1		/* Cabletron Systems */
#define PCI_VENDOR_RAYETHON			0x10b2		/* Raytheon */
#define PCI_VENDOR_DATABOOK			0x10b3		/* Databook */
#define PCI_VENDOR_STB					0x10b4		/* STB Systems */
#define PCI_VENDOR_PLX					0x10b5		/* PLX Technology */
#define PCI_VENDOR_MADGE				0x10b6		/* Madge Networks */
#define PCI_VENDOR_3COM					0x10b7		/* 3Com */
#define PCI_VENDOR_SMC					0x10b8		/* Standard Microsystems */
#define PCI_VENDOR_ALI					0x10b9		/* Acer Labs */
#define PCI_VENDOR_MITSUBISHIELEC	0x10ba		/* Mitsubishi Electronics */
#define PCI_VENDOR_DAPHA				0x10bb		/* Dapha Electronics */
#define PCI_VENDOR_ALR					0x10bc		/* Advanced Logic Research */
#define PCI_VENDOR_SURECOM				0x10bd		/* Surecom Technology */
#define PCI_VENDOR_TSENGLABS			0x10be		/* Tseng Labs International */
#define PCI_VENDOR_MOST					0x10bf		/* Most */
#define PCI_VENDOR_BOCA					0x10c0		/* Boca Research */
#define PCI_VENDOR_ICM					0x10c1		/* ICM */
#define PCI_VENDOR_AUSPEX				0x10c2		/* Auspex Systems */
#define PCI_VENDOR_SAMSUNGSEMI		0x10c3		/* Samsung Semiconductors */
#define PCI_VENDOR_AWARD				0x10c4		/* Award Software Int'l */
#define PCI_VENDOR_XEROX				0x10c5		/* Xerox */
#define PCI_VENDOR_RAMBUS				0x10c6		/* Rambus */
#define PCI_VENDOR_MEDIAVIS			0x10c7		/* Media Vision */
#define PCI_VENDOR_NEOMAGIC			0x10c8		/* Neomagic */
#define PCI_VENDOR_DATAEXPERT			0x10c9		/* Dataexpert */
#define PCI_VENDOR_FUJITSU				0x10ca		/* Fujitsu */
#define PCI_VENDOR_OMRON				0x10cb		/* Omron */
#define PCI_VENDOR_MENTOR				0x10cc		/* Mentor ARC */
#define PCI_VENDOR_ADVSYS				0x10cd		/* Advanced System Products */
#define PCI_VENDOR_RADIUS				0x10ce		/* Radius */
#define PCI_VENDOR_FUJITSU4			0x10cf		/* Fujitsu (4th PCI Vendor ID) */
#define PCI_VENDOR_FUJITSU2			0x10d0		/* Fujitsu (2nd PCI Vendor ID) */
#define PCI_VENDOR_FUTUREPLUS			0x10d1		/* Future+ Systems */
#define PCI_VENDOR_MOLEX				0x10d2		/* Molex */
#define PCI_VENDOR_JABIL				0x10d3		/* Jabil Circuit */
#define PCI_VENDOR_HAULON				0x10d4		/* Hualon Microelectronics */
#define PCI_VENDOR_AUTOLOGIC			0x10d5		/* Autologic */
#define PCI_VENDOR_CETIA				0x10d6		/* Cetia */
#define PCI_VENDOR_BCM					0x10d7		/* BCM Advanced */
#define PCI_VENDOR_APL					0x10d8		/* Advanced Peripherals Labs */
#define PCI_VENDOR_MACRONIX			0x10d9		/* Macronix */
#define PCI_VENDOR_THOMASCONRAD		0x10da		/* Thomas-Conrad */
#define PCI_VENDOR_ROHM					0x10db		/* Rohm Research */
#define PCI_VENDOR_CERN					0x10dc		/* CERN/ECP/EDU */
#define PCI_VENDOR_ES					0x10dd		/* Evans & Sutherland */
#define PCI_VENDOR_NVIDIA				0x10de		/* NVIDIA */
#define PCI_VENDOR_EMULEX				0x10df		/* Emulex */
#define PCI_VENDOR_IMS					0x10e0		/* Integrated Micro Solutions */
#define PCI_VENDOR_TEKRAM				0x10e1		/* Tekram Technology (1st PCI Vendor ID) */
#define PCI_VENDOR_APTIX				0x10e2		/* Aptix */
#define PCI_VENDOR_NEWBRIDGE			0x10e3		/* Newbridge Microsystems / Tundra Semiconductor */
#define PCI_VENDOR_TANDEM				0x10e4		/* Tandem Computers */
#define PCI_VENDOR_MICROINDUSTRIES	0x10e5		/* Micro Industries */
#define PCI_VENDOR_GAINBERY			0x10e6		/* Gainbery Computer Products */
#define PCI_VENDOR_VADEM				0x10e7		/* Vadem */
#define PCI_VENDOR_AMCIRCUITS			0x10e8		/* Applied Micro Circuits */
#define PCI_VENDOR_ALPSELECTIC		0x10e9		/* Alps Electric */
#define PCI_VENDOR_INTEGRAPHICS		0x10ea		/* Integraphics Systems */
#define PCI_VENDOR_ARTISTSGRAPHICS	0x10eb		/* Artists Graphics */
#define PCI_VENDOR_REALTEK				0x10ec		/* Realtek Semiconductor */
#define PCI_VENDOR_ASCIICORP			0x10ed		/* ASCII */
#define PCI_VENDOR_XILINX				0x10ee		/* Xilinx */
#define PCI_VENDOR_RACORE				0x10ef		/* Racore Computer Products */
#define PCI_VENDOR_PERITEK				0x10f0		/* Peritek */
#define PCI_VENDOR_TYAN					0x10f1		/* Tyan Computer */
#define PCI_VENDOR_ACHME				0x10f2		/* Achme Computer */
#define PCI_VENDOR_ALARIS				0x10f3		/* Alaris */
#define PCI_VENDOR_SMOS					0x10f4		/* S-MOS Systems */
#define PCI_VENDOR_NKK					0x10f5		/* NKK */
#define PCI_VENDOR_CREATIVE			0x10f6		/* Creative Electronic Systems */
#define PCI_VENDOR_MATSUSHITA			0x10f7		/* Matsushita */
#define PCI_VENDOR_ALTOS				0x10f8		/* Altos India */
#define PCI_VENDOR_PCDIRECT			0x10f9		/* PC Direct */
#define PCI_VENDOR_TRUEVISIO			0x10fa		/* Truevision */
#define PCI_VENDOR_THESYS				0x10fb		/* Thesys Ges. F. Mikroelektronik */
#define PCI_VENDOR_IODATA				0x10fc		/* I-O Data Device */
#define PCI_VENDOR_SOYO					0x10fd		/* Soyo Technology */
#define PCI_VENDOR_FAST					0x10fe		/* Fast Electronic */
#define PCI_VENDOR_NCUBE				0x10ff		/* NCube */
#define PCI_VENDOR_JAZZ					0x1100		/* Jazz Multimedia */
#define PCI_VENDOR_INITIO				0x1101		/* Initio */
#define PCI_VENDOR_CREATIVELABS		0x1102		/* Creative Labs */
#define PCI_VENDOR_TRIONES				0x1103		/* Triones Technologies */
#define PCI_VENDOR_RASTEROPS			0x1104		/* RasterOps */
#define PCI_VENDOR_SIGMA				0x1105		/* Sigma Designs */
#define PCI_VENDOR_VIATECH				0x1106		/* VIA Technologies */
#define PCI_VENDOR_STRATIS				0x1107		/* Stratus Computer */
#define PCI_VENDOR_PROTEON				0x1108		/* Proteon */
#define PCI_VENDOR_COGENT				0x1109		/* Cogent Data Technologies */
#define PCI_VENDOR_SIEMENS				0x110a		/* Siemens AG / Siemens Nixdorf AG */
#define PCI_VENDOR_XENON				0x110b		/* Xenon Microsystems */
#define PCI_VENDOR_MINIMAX				0x110c		/* Mini-Max Technology */
#define PCI_VENDOR_ZNYX					0x110d		/* Znyx Advanced Systems */
#define PCI_VENDOR_CPUTECH				0x110e		/* CPU Technology */
#define PCI_VENDOR_ROSS					0x110f		/* Ross Technology */
#define PCI_VENDOR_POWERHOUSE			0x1110		/* Powerhouse Systems */
#define PCI_VENDOR_SCO					0x1111		/* Santa Cruz Operation */
#define PCI_VENDOR_RNS					0x1112		/* RNS */
#define PCI_VENDOR_ACCTON				0x1113		/* Accton Technology */
#define PCI_VENDOR_ATMEL				0x1114		/* Atmel */
#define PCI_VENDOR_DUPONT				0x1115		/* DuPont Pixel Systems */
#define PCI_VENDOR_DATATRANSLATION	0x1116		/* Data Translation */
#define PCI_VENDOR_DATACUBE			0x1117		/* Datacube */
#define PCI_VENDOR_BERG					0x1118		/* Berg Electronics */
#define PCI_VENDOR_VORTEX				0x1119		/* Vortex Computer Systems */
#define PCI_VENDOR_EFFICIENTNETS		0x111a		/* Efficent Networks */
#define PCI_VENDOR_TELEDYNE			0x111b		/* Teledyne Electronic Systems */
#define PCI_VENDOR_TRICORD				0x111c		/* Tricord Systems */
#define PCI_VENDOR_IDT					0x111d		/* IDT */
#define PCI_VENDOR_ELDEC				0x111e		/* Eldec */
#define PCI_VENDOR_PDI					0x111f		/* Prescision Digital Images */
#define PCI_VENDOR_EMC					0x1120		/* Emc */
#define PCI_VENDOR_ZILOG				0x1121		/* Zilog */
#define PCI_VENDOR_MULTITECH			0x1122		/* Multi-tech Systems */
#define PCI_VENDOR_LEUTRON				0x1124		/* Leutron Vision */
#define PCI_VENDOR_EUROCORE			0x1125		/* Eurocore/Vigra */
#define PCI_VENDOR_VIGRA				0x1126		/* Vigra */
#define PCI_VENDOR_FORE					0x1127		/* FORE Systems */
#define PCI_VENDOR_FIRMWORKS			0x1129		/* Firmworks */
#define PCI_VENDOR_HERMES				0x112a		/* Hermes Electronics */
#define PCI_VENDOR_LINOTYPE			0x112b		/* Linotype */
#define PCI_VENDOR_RAVICAD				0x112d		/* Ravicad */
#define PCI_VENDOR_INFOMEDIA			0x112e		/* Infomedia Microelectronics */
#define PCI_VENDOR_IMAGINGTECH		0x112f		/* Imaging Technlogy */
#define PCI_VENDOR_COMPUTERVISION	0x1130		/* Computervision */
#define PCI_VENDOR_PHILIPS				0x1131		/* Philips */
#define PCI_VENDOR_MITEL				0x1132		/* Mitel */
#define PCI_VENDOR_EICON				0x1133		/* Eicon Technology */
#define PCI_VENDOR_MCS					0x1134		/* Mercury Computer Systems */
#define PCI_VENDOR_FUJIXEROX			0x1135		/* Fuji Xerox */
#define PCI_VENDOR_MOMENTUM			0x1136		/* Momentum Data Systems */
#define PCI_VENDOR_CISCO				0x1137		/* Cisco Systems */
#define PCI_VENDOR_ZIATECH				0x1138		/* Ziatech */
#define PCI_VENDOR_DYNPIC				0x1139		/* Dynamic Pictures */
#define PCI_VENDOR_FWB					0x113a		/* FWB */
#define PCI_VENDOR_CYCLONE				0x113c		/* Cyclone Micro */
#define PCI_VENDOR_LEADINGEDGE		0x113d		/* Leading Edge */
#define PCI_VENDOR_SANYO				0x113e		/* Sanyo Electric */
#define PCI_VENDOR_EQUINOX				0x113f		/* Equinox Systems */
#define PCI_VENDOR_INTERVOICE			0x1140		/* Intervoice */
#define PCI_VENDOR_CREST				0x1141		/* Crest Microsystem */
#define PCI_VENDOR_ALLIANCE			0x1142		/* Alliance Semiconductor */
#define PCI_VENDOR_NETPOWER			0x1143		/* NetPower */
#define PCI_VENDOR_CINMILACRON		0x1144		/* Cincinnati Milacron */
#define PCI_VENDOR_WORKBIT				0x1145		/* Workbit */
#define PCI_VENDOR_FORCE				0x1146		/* Force Computers */
#define PCI_VENDOR_INTERFACE			0x1147		/* Interface */
#define PCI_VENDOR_SCHNEIDERKOCH		0x1148		/* Schneider & Koch */
#define PCI_VENDOR_WINSYSTEM			0x1149		/* Win System */
#define PCI_VENDOR_VMIC					0x114a		/* VMIC */
#define PCI_VENDOR_CANOPUS				0x114b		/* Canopus */
#define PCI_VENDOR_ANNABOOKS			0x114c		/* Annabooks */
#define PCI_VENDOR_IC					0x114d		/* IC */
#define PCI_VENDOR_NIKON				0x114e		/* Nikon Systems */
#define PCI_VENDOR_DIGI					0x114f		/* Digi International */
#define PCI_VENDOR_TMC					0x1150		/* Thinking Machines */
#define PCI_VENDOR_JAE					0x1151		/* JAE Electronics */
#define PCI_VENDOR_MEGATEK				0x1152		/* Megatek */
#define PCI_VENDOR_LANDWIN				0x1153		/* Land Win Electronic */
#define PCI_VENDOR_MELCO				0x1154		/* Melco */
#define PCI_VENDOR_PINETECH			0x1155		/* Pine Technology */
#define PCI_VENDOR_PERISCOPE			0x1156		/* Periscope Engineering */
#define PCI_VENDOR_AVSYS				0x1157		/* Avsys */
#define PCI_VENDOR_VOARX				0x1158		/* Voarx R & D */
#define PCI_VENDOR_MUTECH				0x1159		/* Mutech */
#define PCI_VENDOR_HARLEQUIN			0x115a		/* Harlequin */
#define PCI_VENDOR_PARALLAX			0x115b		/* Parallax Graphics */
#define PCI_VENDOR_XIRCOM				0x115d		/* Xircom */
#define PCI_VENDOR_PEERPROTO			0x115e		/* Peer Protocols */
#define PCI_VENDOR_MAXTOR				0x115f		/* Maxtor */
#define PCI_VENDOR_MEGASOFT			0x1160		/* Megasoft */
#define PCI_VENDOR_PFU					0x1161		/* PFU Limited */
#define PCI_VENDOR_OALAB				0x1162		/* OA Laboratory */
#define PCI_VENDOR_RENDITION			0x1163		/* Rendition */
#define PCI_VENDOR_APT					0x1164		/* Advanced Peripherals Technologies */
#define PCI_VENDOR_IMAGRAPH			0x1165		/* Imagraph */
#define PCI_VENDOR_SERVERWORKS		0x1166		/* ServerWorks */
#define PCI_VENDOR_MUTOH				0x1167		/* Mutoh Industries */
#define PCI_VENDOR_THINE				0x1168		/* Thine Electronics */
#define PCI_VENDOR_CDAC					0x1169		/* Centre for Dev. of Advanced Computing */
#define PCI_VENDOR_POLARIS				0x116a		/* Polaris Communications */
#define PCI_VENDOR_CONNECTWARE		0x116b		/* Connectware */
#define PCI_VENDOR_WSTECH				0x116f		/* Workstation Technology */
#define PCI_VENDOR_INVENTEC			0x1170		/* Inventec */
#define PCI_VENDOR_LOUGHSOUND			0x1171		/* Loughborough Sound Images */
#define PCI_VENDOR_ALTERA				0x1172		/* Altera */
#define PCI_VENDOR_ADOBE				0x1173		/* Adobe Systems */
#define PCI_VENDOR_BRIDGEPORT			0x1174		/* Bridgeport Machines */
#define PCI_VENDOR_MIRTRON				0x1175		/* Mitron Computer */
#define PCI_VENDOR_SBE					0x1176		/* SBE */
#define PCI_VENDOR_SILICONENG			0x1177		/* Silicon Engineering */
#define PCI_VENDOR_ALFA					0x1178		/* Alfa */
#define PCI_VENDOR_TOSHIBA2			0x1179		/* Toshiba */
#define PCI_VENDOR_ATREND				0x117a		/* A-Trend Technology */
#define PCI_VENDOR_ATTO					0x117c		/* Atto Technology */
#define PCI_VENDOR_TR					0x117e		/* T/R Systems */
#define PCI_VENDOR_RICOH				0x1180		/* Ricoh */
#define PCI_VENDOR_TELEMATICS			0x1181		/* Telematics International */
#define PCI_VENDOR_FUJIKURA			0x1183		/* Fujikura */
#define PCI_VENDOR_FORKS				0x1184		/* Forks */
#define PCI_VENDOR_DATAWORLD			0x1185		/* Dataworld */
#define PCI_VENDOR_DLINK				0x1186		/* D-Link Systems */
#define PCI_VENDOR_ATL					0x1187		/* Advanced Techonoloy Labratories */
#define PCI_VENDOR_SHIMA				0x1188		/* Shima Seiki Manufacturing */
#define PCI_VENDOR_MATSUSHITA2		0x1189		/* Matsushita Electronics (2nd PCI Vendor ID) */
#define PCI_VENDOR_HILEVEL				0x118a		/* HiLevel Technology */
#define PCI_VENDOR_COROLLARY			0x118c		/* Corrollary */
#define PCI_VENDOR_BITFLOW				0x118d		/* BitFlow */
#define PCI_VENDOR_HERMSTEDT			0x118e		/* Hermstedt */
#define PCI_VENDOR_ACARD				0x1191		/* Acard */
#define PCI_VENDOR_DENSAN				0x1192		/* Densan */
#define PCI_VENDOR_ZEINET				0x1193		/* Zeinet */
#define PCI_VENDOR_TOUCAN				0x1194		/* Toucan Technology */
#define PCI_VENDOR_RATOC				0x1195		/* Ratoc Systems */
#define PCI_VENDOR_HYTEC				0x1196		/* Hytec Electronic */
#define PCI_VENDOR_GAGE					0x1197		/* Gage Applied Sciences */
#define PCI_VENDOR_LAMBDA				0x1198		/* Lambda Systems */
#define PCI_VENDOR_DCA					0x1199		/* Digital Communications Associates */
#define PCI_VENDOR_MINDSHARE			0x119a		/* Mind Share */
#define PCI_VENDOR_OMEGA				0x119b		/* Omega Micro */
#define PCI_VENDOR_ITI					0x119c		/* Information Technology Institute */
#define PCI_VENDOR_BUG					0x119d		/* Bug Sapporo */
#define PCI_VENDOR_FUJITSU3			0x119e		/* Fujitsu (3th PCI Vendor ID) */
#define PCI_VENDOR_BULL					0x119f		/* Bull Hn Information Systems */
#define PCI_VENDOR_CONVEX				0x11a0		/* Convex Computer */
#define PCI_VENDOR_HAMAMATSU			0x11a1		/* Hamamatsu Photonics */
#define PCI_VENDOR_SIERRA2				0x11a2		/* Sierra Research & Technology (2nd PCI Vendor ID) */
#define PCI_VENDOR_BARCO				0x11a4		/* Barco */
#define PCI_VENDOR_MICROUNITY			0x11a5		/* MicroUnity Systems Engineering */
#define PCI_VENDOR_PUREDATA			0x11a6		/* Pure Data */
#define PCI_VENDOR_POWERCC				0x11a7		/* Power Computing */
#define PCI_VENDOR_INNOSYS				0x11a9		/* InnoSys */
#define PCI_VENDOR_ACTEL				0x11aa		/* Actel */
#define PCI_VENDOR_MARVELL				0x11ab		/* Marvell */
#define PCI_VENDOR_CANNON				0x11ac		/* Cannon IS */
#define PCI_VENDOR_LITEON				0x11ad		/* Lite-On Communications */
#define PCI_VENDOR_SCITEX				0x11ae		/* Scitex */
#define PCI_VENDOR_AVID					0x11af		/* Avid Technology */
#define PCI_VENDOR_V3					0x11b0		/* V3 Semiconductor */
#define PCI_VENDOR_APRICOT				0x11b1		/* Apricot Computer */
#define PCI_VENDOR_KODAK				0x11b2		/* Eastman Kodak */
#define PCI_VENDOR_BARR					0x11b3		/* Barr Systems */
#define PCI_VENDOR_LEITECH				0x11b4		/* Leitch Technology */
#define PCI_VENDOR_RADSTONE			0x11b5		/* Radstone Technology */
#define PCI_VENDOR_UNITEDVIDEO		0x11b6		/* United Video */
#define PCI_VENDOR_MOT2					0x11b7		/* Motorola (2nd PCI Vendor ID) */
#define PCI_VENDOR_XPOINT				0x11b8		/* Xpoint Technologies */
#define PCI_VENDOR_PATHLIGHT			0x11b9		/* Pathlight Technology */
#define PCI_VENDOR_VIDEOTRON			0x11ba		/* VideoTron */
#define PCI_VENDOR_PYRAMID				0x11bb		/* Pyramid Technologies */
#define PCI_VENDOR_NETPERIPH			0x11bc		/* Network Peripherals */
#define PCI_VENDOR_PINNACLE			0x11bd		/* Pinnacle Systems */
#define PCI_VENDOR_IMI					0x11be		/* International Microcircuts */
#define PCI_VENDOR_LUCENT				0x11c1		/* Lucent Technologies */
#define PCI_VENDOR_NEC2					0x11c3		/* NEC (2nd PCI Vendor ID) */
#define PCI_VENDOR_DOCTECH				0x11c4		/* Document Technologies */
#define PCI_VENDOR_SHIVA				0x11c5		/* Shiva */
#define PCI_VENDOR_DCMDATA				0x11c7		/* DCM Data Systems */
#define PCI_VENDOR_DOLPHIN				0x11c8		/* Dolphin Interconnect Solutions */
#define PCI_VENDOR_MAGMA				0x11c9		/* Mesa Ridge Technologies (MAGMA) */
#define PCI_VENDOR_LSISYS				0x11ca		/* LSI Systems */
#define PCI_VENDOR_SPECIALIX			0x11cb		/* Specialix Research */
#define PCI_VENDOR_MKC					0x11cc		/* Michels & Kleberhoff Computer */
#define PCI_VENDOR_HAL					0x11cd		/* HAL Computer Systems */
#define PCI_VENDOR_AURAVISION			0x11d1		/* Auravision */
#define PCI_VENDOR_ANALOG				0x11d4		/* Analog Devices */
#define PCI_VENDOR_SEGA					0x11db		/* SEGA Enterprises */
#define PCI_VENDOR_ZORAN				0x11de		/* Zoran */
#define PCI_VENDOR_QUICKLOGIC			0x11e3		/* QuickLogic */
#define PCI_VENDOR_COMPEX				0x11f6		/* Compex */
#define PCI_VENDOR_PMCSIERRA			0x11f8		/* PMC-Sierra */
#define PCI_VENDOR_COMTROL				0x11fe		/* Comtrol */
#define PCI_VENDOR_CYCLADES			0x120e		/* Cyclades */
#define PCI_VENDOR_ESSENTIAL			0x120f		/* Essential Communications */
#define PCI_VENDOR_O2MICRO				0x1217		/* O2 Micro */
#define PCI_VENDOR_3DFX					0x121a		/* 3Dfx Interactive */
#define PCI_VENDOR_ARIEL				0x1220		/* Ariel */
#define PCI_VENDOR_HEURICON			0x1223		/* Heurikon/Computer Products */
#define PCI_VENDOR_AZTECH				0x122d		/* Aztech */
#define PCI_VENDOR_3DO					0x1239		/* The 3D0 Company */
#define PCI_VENDOR_CCUBE				0x123f		/* C-Cube Microsystems */
#define PCI_VENDOR_JNI					0x1242		/* JNI */
#define PCI_VENDOR_AVM					0x1244		/* AVM */
#define PCI_VENDOR_SAMSUNGELEC2		0x1249		/* Samsung Electronics (2nd vendor ID) */
#define PCI_VENDOR_STALLION			0x124d		/* Stallion Technologies */
#define PCI_VENDOR_LINEARSYS			0x1254		/* Linear Systems */
#define PCI_VENDOR_COREGA				0x1259		/* Corega */
#define PCI_VENDOR_ASIX					0x125b		/* ASIX Electronics */
#define PCI_VENDOR_AURORA				0x125c		/* Aurora Technologies */
#define PCI_VENDOR_ESSTECH				0x125d		/* ESS Technology */
#define PCI_VENDOR_INTERSIL			0x1260		/* Intersil */
#define PCI_VENDOR_NORTEL				0x126c		/* Nortel Networks (Northern Telecom) */
#define PCI_VENDOR_SILMOTION			0x126f		/* Silicon Motion */
#define PCI_VENDOR_ENSONIQ				0x1274		/* Ensoniq */
#define PCI_VENDOR_NETAPP				0x1275		/* Network Appliance */
#define PCI_VENDOR_TRANSMETA			0x1279		/* Transmeta */
#define PCI_VENDOR_ROCKWELL			0x127a		/* Rockwell Semiconductor Systems */
#define PCI_VENDOR_DAVICOM				0x1282		/* Davicom Semiconductor */
#define PCI_VENDOR_ITE					0x1283		/* Integrated Technology Express */
#define PCI_VENDOR_ESSTECH2			0x1285		/* ESS Technology */
#define PCI_VENDOR_TRITECH				0x1292		/* TriTech Microelectronics */
#define PCI_VENDOR_KOFAX				0x1296		/* Kofax Image Products */
#define PCI_VENDOR_ALTEON				0x12ae		/* Alteon */
#define PCI_VENDOR_RISCOM				0x12aa		/* RISCom */
#define PCI_VENDOR_USR					0x12b9		/* US Robotics (3Com) */
#define PCI_VENDOR_USR2					0x16ec		/* US Robotics */
#define PCI_VENDOR_PICTUREEL			0x12c5		/* Picture Elements */
#define PCI_VENDOR_NVIDIA_SGS			0x12d2		/* Nvidia & SGS-Thomson Microelectronics */
#define PCI_VENDOR_PERICOM				0x12d8		/* Pericom Semiconductors */
#define PCI_VENDOR_RAINBOW				0x12de		/* Rainbow Technologies */
#define PCI_VENDOR_DATUM				0x12e2		/* Datum Inc. Bancomm-Timing Division */
#define PCI_VENDOR_AUREAL				0x12eb		/* Aureal Semiconductor */
#define PCI_VENDOR_JUNIPER				0x1304		/* Juniper Networks */
#define PCI_VENDOR_ADMTEK				0x1317		/* ADMtek */
#define PCI_VENDOR_PACKETENGINES		0x1318		/* Packet Engines */
#define PCI_VENDOR_FORTEMEDIA			0x1319		/* Forte Media */
#define PCI_VENDOR_SIIG					0x131f		/* Siig */
#define PCI_VENDOR_MICROMEMORY		0x1332		/* Micro Memory */
#define PCI_VENDOR_DOMEX				0x134a		/* Domex */
#define PCI_VENDOR_QUATECH				0x135c		/* Quatech */
#define PCI_VENDOR_LMC					0x1376		/* LAN Media */
#define PCI_VENDOR_NETGEAR				0x1385		/* Netgear */
#define PCI_VENDOR_MOXA					0x1393		/* Moxa Technologies */
#define PCI_VENDOR_LEVELONE			0x1394		/* Level One */
#define PCI_VENDOR_COLOGNECHIP		0x1397		/* Cologne Chip Designs */
#define PCI_VENDOR_ALACRITECH			0x139a		/* Alacritech */
#define PCI_VENDOR_HIFN					0x13a3		/* Hifn */
#define PCI_VENDOR_EXAR					0x13a8		/* EXAR */
#define PCI_VENDOR_3WARE				0x13c1		/* 3ware */
#define PCI_VENDOR_ABOCOM				0x13d1		/* AboCom Systems */
#define PCI_VENDOR_PHOBOS				0x13d8		/* Phobos */
#define PCI_VENDOR_NETBOOST			0x13dc		/* NetBoost */
#define PCI_VENDOR_SUNDANCETI			0x13f0		/* Sundance Technology */
#define PCI_VENDOR_CMEDIA				0x13f6		/* C-Media Electronics */
#define PCI_VENDOR_ADVANTECH			0x13fe		/* Advantech */
#define PCI_VENDOR_LAVA					0x1407		/* Lava Semiconductor Manufacturing */
#define PCI_VENDOR_SUNIX				0x1409		/* SUNIX */
#define PCI_VENDOR_ICENSEMBLE			0x1412		/* IC Ensemble / VIA Technologies */
#define PCI_VENDOR_MICROSOFT			0x1414		/* Microsoft */
#define PCI_VENDOR_OXFORDSEMI			0x1415		/* Oxford Semiconductor */
#define PCI_VENDOR_CHELSIO				0x1425		/* Chelsio Communications */
#define PCI_VENDOR_TAMARACK			0x143d		/* Tamarack Microelectronics */
#define PCI_VENDOR_SAMSUNGELEC3		0x144d		/* Samsung Electronics (3rd vendor ID) */
#define PCI_VENDOR_ASKEY				0x144f		/* Askey Computer */
#define PCI_VENDOR_AVERMEDIA			0x1461		/* Avermedia Technologies */
#define PCI_VENDOR_SYSTEMBASE			0x14a1		/* System Base */
#define PCI_VENDOR_MARVELL2			0x1b4b		/* Marvell */
#define PCI_VENDOR_AIRONET				0x14b9		/* Aironet Wireless Communications */
#define PCI_VENDOR_COMPAL				0x14c0		/* COMPAL Electronics */
#define PCI_VENDOR_MYRICOM				0x14c1		/* Myricom */
#define PCI_VENDOR_TITAN				0x14d2		/* Titan Electronics */
#define PCI_VENDOR_AVLAB				0x14db		/* Avlab Technology */
#define PCI_VENDOR_INVERTEX			0x14e1		/* Invertex */
#define PCI_VENDOR_BROADCOM			0x14e4		/* Broadcom */
#define PCI_VENDOR_PLANEX				0x14ea		/* Planex Communications */
#define PCI_VENDOR_CONEXANT			0x14f1		/* Conexant Systems */
#define PCI_VENDOR_DELTA				0x1500		/* Delta Electronics */
#define PCI_VENDOR_ENE					0x1524		/* ENE Technology */
#define PCI_VENDOR_TERRATEC			0x153b		/* TerraTec Electronic */
#define PCI_VENDOR_PERLE				0x155f		/* Perle Systems */
#define PCI_VENDOR_SOLIDUM				0x1588		/* Solidum Systems */
#define PCI_VENDOR_SYBA					0x1592		/* Syba */
#define PCI_VENDOR_FARADAY				0x159b		/* Faraday Technology */
#define PCI_VENDOR_GEOCAST				0x15a1		/* Geocast Network Systems */
#define PCI_VENDOR_BLUESTEEL			0x15ab		/* Bluesteel Networks */
#define PCI_VENDOR_VMWARE				0x15ad		/* VMware */
#define PCI_VENDOR_AGILENT				0x15bc		/* Agilent Technologies */
#define PCI_VENDOR_EUMITCOM			0x1638		/* Eumitcom */
#define PCI_VENDOR_NETSEC				0x1660		/* NetSec */
#define PCI_VENDOR_SIBYTE				0x166d		/* Broadcom (SiByte) */
#define PCI_VENDOR_MYSON				0x1516		/* Myson-Century Technology */
#define PCI_VENDOR_MELLANOX			0x15b3		/* Mellanox Technologies */
#define PCI_VENDOR_NDC					0x15e8		/* National Datacomm */
#define PCI_VENDOR_ACTIONTEC			0x1668		/* Action Tec Electronics */
#define PCI_VENDOR_ATHEROS				0x168c		/* Atheros Communications */
#define PCI_VENDOR_GLOBALSUN			0x16ab		/* Global Sun Tech */
#define PCI_VENDOR_SAFENET				0x16ae		/* SafeNet */
#define PCI_VENDOR_MICREL				0x16c6		/* Micrel */
#define PCI_VENDOR_NETOCTAVE			0x170b		/* Netoctave */
#define PCI_VENDOR_LINKSYS				0x1737		/* Linksys */
#define PCI_VENDOR_ALTIMA				0x173b		/* Altima */
#define PCI_VENDOR_ANTARES				0x1754		/* Antares Microsystems */
#define PCI_VENDOR_CAVIUM				0x177d		/* Cavium */
#define PCI_VENDOR_FZJZEL				0x1796		/* FZ Juelich / ZEL */
#define PCI_VENDOR_BELKIN				0x1799		/* Belkin */
#define PCI_VENDOR_HAWKING				0x17b3		/* Hawking Technology */
#define PCI_VENDOR_SANDBURST			0x17ba		/* Sandburst */
#define PCI_VENDOR_NETCHIP				0x17cc		/* PLX Technology (NetChip) */
#define PCI_VENDOR_I4					0x17cf		/* I4 */
#define PCI_VENDOR_ARECA				0x17d3		/* Areca */
#define PCI_VENDOR_S2IO					0x17d5		/* S2io Technologies */
#define PCI_VENDOR_RDC					0x17F3		/* RDC Semiconductor */
#define PCI_VENDOR_LINKSYS2			0x17fe		/* Linksys */
#define PCI_VENDOR_RALINK				0x1814		/* Ralink Technologies */
#define PCI_VENDOR_RMI					0x182e		/* Raza Microelectronics Inc. (Broadcom) */
#define PCI_VENDOR_NETLOGIC			0x184e		/* Netlogic Microsystems (Broadcom) */
#define PCI_VENDOR_BBELEC				0x1896		/* B & B Electronics */
#define PCI_VENDOR_XGI					0x18ca		/* XGI Technology */
#define PCI_VENDOR_RENESAS				0x1912		/* Renesas Technologies */
#define PCI_VENDOR_FREESCALE			0x1957		/* Freescale Semiconductor */
#define PCI_VENDOR_ATTANSIC			0x1969		/* Attansic Technologies */
#define PCI_VENDOR_JMICRON				0x197b		/* JMicron Technology */
#define PCI_VENDOR_ASPEED				0x1a03		/* ASPEED Technology */
#define PCI_VENDOR_EVE					0x1adb		/* EVE */
#define PCI_VENDOR_QUMRANET			0x1af4		/* Qumranet */
#define PCI_VENDOR_ASMEDIA				0x1b21		/* ASMedia */
#define PCI_VENDOR_FRESCO				0x1b73		/* Fresco Logic */
#define PCI_VENDOR_QINHENG2			0x1c00		/* Nanjing QinHeng Electronics (PCIe) */
#define PCI_VENDOR_SYMPHONY2			0x1c1c		/* Symphony Labs (2nd PCI Vendor ID) */
#define PCI_VENDOR_TEKRAM2				0x1de1		/* Tekram Technology (2nd PCI Vendor ID) */
#define PCI_VENDOR_SUNIX2				0x1fd4		/* SUNIX Co */
#define PCI_VENDOR_HINT					0x3388		/* HiNT */
#define PCI_VENDOR_3DLABS				0x3d3d		/* 3D Labs */
#define PCI_VENDOR_AVANCE2				0x4005		/* Avance Logic (2nd PCI Vendor ID) */
#define PCI_VENDOR_ADDTRON				0x4033		/* Addtron Technology */
#define PCI_VENDOR_QINHENG				0x4348		/* Nanjing QinHeng Electronics */
#define PCI_VENDOR_ICOMPRESSION		0x4444		/* Conexant (iCompression) */
#define PCI_VENDOR_INDCOMPSRC			0x494f		/* Industrial Computer Source */
#define PCI_VENDOR_NETVIN				0x4a14		/* NetVin */
#define PCI_VENDOR_BUSLOGIC2			0x4b10		/* Buslogic (2nd PCI Vendor ID) */
#define PCI_VENDOR_MEDIAQ				0x4d51		/* MediaQ */
#define PCI_VENDOR_GUILLEMOT			0x5046		/* Guillemot */
#define PCI_VENDOR_TURTLE_BEACH		0x5053		/* Turtle Beach */
#define PCI_VENDOR_S3					0x5333		/* S3 */
#define PCI_VENDOR_NETPOWER2			0x5700		/* NetPower (2nd PCI Vendor ID) */
#define PCI_VENDOR_XENSOURCE			0x5853		/* XenSource, Inc. */
#define PCI_VENDOR_C4T					0x6374		/* c't Magazin */
#define PCI_VENDOR_DCI					0x6666		/* Decision Computer */
#define PCI_VENDOR_KURUSUGAWA			0x6809		/* Kurusugawa Electronics */
#define PCI_VENDOR_PCHDTV				0x7063		/* pcHDTV */
#define PCI_VENDOR_QUANCOM				0x8008		/* QUANCOM Electronic GmbH */
#define PCI_VENDOR_INTEL				0x8086		/* Intel */
#define PCI_VENDOR_VIRTUALBOX			0x80ee		/* VirtualBox */
#define PCI_VENDOR_TRIGEM2				0x8800		/* Trigem Computer (2nd PCI Vendor ID) */
#define PCI_VENDOR_PROLAN				0x8c4a		/* ProLAN */
#define PCI_VENDOR_COMPUTONE			0x8e0e		/* Computone */
#define PCI_VENDOR_KTI					0x8e2e		/* KTI */
#define PCI_VENDOR_ADP					0x9004		/* Adaptec */
#define PCI_VENDOR_ADP2					0x9005		/* Adaptec (2nd PCI Vendor ID) */
#define PCI_VENDOR_ATRONICS			0x907f		/* Atronics */
#define PCI_VENDOR_NETMOS				0x9710		/* Netmos */
#define PCI_VENDOR_PARALLELS			0xaaaa		/* Parallels */
#define PCI_VENDOR_CHRYSALIS			0xcafe		/* Chrysalis-ITS */
#define PCI_VENDOR_MIDDLE_DIGITAL	0xdeaf		/* Middle Digital */
#define PCI_VENDOR_ARC					0xedd8		/* ARC Logic */
#define PCI_VENDOR_INVALID				0xffff		/* INVALID VENDOR ID */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_PCI_VENDOR_IDS_H__ */
