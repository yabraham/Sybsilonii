
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    usb_device_ids.h                                                                **
 **  Description: This is the header file for USB/USB-X and USBe device IDs as defined by the     **
 **               USB-SIG.                                                                        **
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

/*
 * NOTE: a fairly complete list of USB codes can be found at:
 *	http://www.usbdatabase.com/
 * (but it doesn't always seem to match vendor documentation)
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_USB_DEVICE_IDS_H__ )
#define __SYBSILONII_USB_DEVICE_IDS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/*
 * List of defined USB devices (grouped by vendor)
 * --------------------------------------------------------------------------------------
 */

/* 3COM Products */
#define USB_DEVICE_3COM_3C985	0x0001		/* 3c985 Gigabit Ethernet */
#define USB_DEVICE_3COM_3C996	0x0003		/* 3c996 10/100/1000 Ethernet */
#define USB_DEVICE_3COM_3C556MODEM	0x1007		/* 3c556 V.90 Mini-USB Modem */
#define USB_DEVICE_3COM_3C940	0x1700		/* 3c940 Gigabit Ethernet */
#define USB_DEVICE_3COM_3C339	0x3390		/* 3c339 TokenLink Velocity */
#define USB_DEVICE_3COM_3C359	0x3590		/* 3c359 TokenLink Velocity XL */
#define USB_DEVICE_3COM_3C450TX	0x4500		/* 3c450-TX 10/100 Ethernet */
#define USB_DEVICE_3COM_3C575TX	0x5057		/* 3c575-TX 10/100 Ethernet */
#define USB_DEVICE_3COM_3C575BTX	0x5157		/* 3CCFE575BT 10/100 Ethernet */
#define USB_DEVICE_3COM_3C575CTX	0x5257		/* 3CCFE575CT 10/100 Ethernet */
#define USB_DEVICE_3COM_3C590	0x5900		/* 3c590 Ethernet */
#define USB_DEVICE_3COM_3C595TX	0x5950		/* 3c595-TX 10/100 Ethernet */
#define USB_DEVICE_3COM_3C595T4	0x5951		/* 3c595-T4 10/100 Ethernet */
#define USB_DEVICE_3COM_3C595MII	0x5952		/* 3c595-MII 10/100 Ethernet */
#define USB_DEVICE_3COM_3C555	0x5055		/* 3c555 10/100 Mini-USB Ethernet */
#define USB_DEVICE_3COM_3C154G72	0x6001		/* 3CRWE154G72 Wireless LAN Adapter */
#define USB_DEVICE_3COM_3C556	0x6055		/* 3c556 10/100 Mini-USB Ethernet */
#define USB_DEVICE_3COM_3C556B	0x6056		/* 3c556B 10/100 Mini-USB Ethernet */
#define USB_DEVICE_3COM_3C656_E	0x6560		/* 3CCFEM656 10/100 Ethernet */
#define USB_DEVICE_3COM_3C656_M	0x6561		/* 3CCFEM656 56k Modem */
#define USB_DEVICE_3COM_3C656B_E	0x6562		/* 3CCFEM656B 10/100 Ethernet */
#define USB_DEVICE_3COM_3C656B_M	0x6563		/* 3CCFEM656B 56k Modem */
#define USB_DEVICE_3COM_3C656C_E	0x6564		/* 3CXFEM656C 10/100 Ethernet */
#define USB_DEVICE_3COM_3C656C_M	0x6565		/* 3CXFEM656C 56k Modem */
#define USB_DEVICE_3COM_3CSOHO100TX	0x7646		/* 3cSOHO100-TX 10/100 Ethernet */
#define USB_DEVICE_3COM_3CRWE777A	0x7770		/* 3crwe777a AirConnect */
#define USB_DEVICE_3COM_3C804	0x7980		/* 3c804 FDDILink SAS */
#define USB_DEVICE_3COM_TOKEN	0x8811		/* Token Ring */
#define USB_DEVICE_3COM_3C900TPO	0x9000		/* 3c900-TPO Ethernet */
#define USB_DEVICE_3COM_3C900COMBO	0x9001		/* 3c900-COMBO Ethernet */
#define USB_DEVICE_3COM_3C905TX	0x9050		/* 3c905-TX 10/100 Ethernet */
#define USB_DEVICE_3COM_3C905T4	0x9051		/* 3c905-T4 10/100 Ethernet */
#define USB_DEVICE_3COM_3C900BTPO	0x9004		/* 3c900B-TPO Ethernet */
#define USB_DEVICE_3COM_3C900BCOMBO	0x9005		/* 3c900B-COMBO Ethernet */
#define USB_DEVICE_3COM_3C900BTPC	0x9006		/* 3c900B-TPC Ethernet */
#define USB_DEVICE_3COM_3C905BTX	0x9055		/* 3c905B-TX 10/100 Ethernet */
#define USB_DEVICE_3COM_3C905BT4	0x9056		/* 3c905B-T4 10/100 Ethernet */
#define USB_DEVICE_3COM_3C905BCOMBO	0x9058		/* 3c905B-COMBO 10/100 Ethernet */
#define USB_DEVICE_3COM_3C905BFX	0x905a		/* 3c905B-FX 100 Ethernet */
#define USB_DEVICE_3COM_3C905CTX	0x9200		/* 3c905C-TX 10/100 Ethernet w/ mngmt */
#define USB_DEVICE_3COM_3C905CXTX	0x9201		/* 3c905CX-TX 10/100 Ethernet w/ mngmt */
#define USB_DEVICE_3COM_3C920BEMBW	0x9202		/* 3c920B-EMB-WNM Integrated Fast Ethernet */
#define USB_DEVICE_3COM_3C910SOHOB	0x9300		/* 3c910 OfficeConnect 10/100B Ethernet */
#define USB_DEVICE_3COM_3C980SRV	0x9800		/* 3c980 Server Adapter 10/100 Ethernet */
#define USB_DEVICE_3COM_3C980CTXM	0x9805		/* 3c980C-TXM 10/100 Ethernet */
#define USB_DEVICE_3COM_3CR990	0x9900		/* 3c990-TX 10/100 Ethernet w/ 3XP */
#define USB_DEVICE_3COM_3CR990TX95	0x9902		/* 3CR990-TX-95 10/100 Ethernet w/ 3XP */
#define USB_DEVICE_3COM_3CR990TX97	0x9903		/* 3CR990-TX-97 10/100 Ethernet w/ 3XP */
#define USB_DEVICE_3COM_3C990B	0x9904		/* 3c990B 10/100 Ethernet w/ 3XP */
#define USB_DEVICE_3COM_3CR990FX	0x9905		/* 3CR990-FX 100 Ethernet w/ 3XP */
#define USB_DEVICE_3COM_3CR990SVR95	0x9908		/* 3CR990-SVR-95 10/100 Ethernet w/ 3XP */
#define USB_DEVICE_3COM_3CR990SVR97	0x9909		/* 3CR990-SVR-97 10/100 Ethernet w/ 3XP */
#define USB_DEVICE_3COM_3C990BSVR	0x990a		/* 3c990BSVR 10/100 Ethernet w/ 3XP */

/* 3Dfx Interactive products */
#define USB_DEVICE_3DFX_VOODOO	0x0001		/* Voodoo */
#define USB_DEVICE_3DFX_VOODOO2	0x0002		/* Voodoo2 */
#define USB_DEVICE_3DFX_BANSHEE	0x0003		/* Banshee */
#define USB_DEVICE_3DFX_VOODOO3	0x0005		/* Voodoo3 */
#define USB_DEVICE_3DFX_VOODOO5	0x0009		/* Voodoo 4/5 */

/* 3D Labs products */
#define USB_DEVICE_3DLABS_300SX	0x0001		/* GLINT 300SX */
#define USB_DEVICE_3DLABS_500TX	0x0002		/* GLINT 500TX */
#define USB_DEVICE_3DLABS_DELTA	0x0003		/* GLINT DELTA */
#define USB_DEVICE_3DLABS_PERMEDIA	0x0004		/* GLINT Permedia */
#define USB_DEVICE_3DLABS_500MX	0x0006		/* GLINT 500MX */
#define USB_DEVICE_3DLABS_PERMEDIA2	0x0007		/* GLINT Permedia 2 */
#define USB_DEVICE_3DLABS_GAMMA	0x0008		/* GLINT GAMMA */
#define USB_DEVICE_3DLABS_PERMEDIA2V	0x0009		/* GLINT Permedia 2V */
#define USB_DEVICE_3DLABS_PERMEDIA3	0x000a		/* GLINT Permedia 3 */
#define USB_DEVICE_3DLABS_WILDCAT5110	0x07a2		/* WILDCAT 5110 */

/* 3ware products */
#define USB_DEVICE_3WARE_ESCALADE	0x1000		/* Escalade ATA RAID Controller */
#define USB_DEVICE_3WARE_ESCALADE_ASIC	0x1001		/* Escalade ATA RAID 7000/8000 Series Controller */
#define USB_DEVICE_3WARE_9000	0x1002		/* 9000 Series RAID */
#define USB_DEVICE_3WARE_9550	0x1003		/* 9550 Series RAID */
#define USB_DEVICE_3WARE_9650	0x1004		/* 9650 Series RAID */
#define USB_DEVICE_3WARE_9690	0x1005		/* 9690 Series RAID */
#define USB_DEVICE_3WARE_9750	0x1010		/* 9750 Series RAID */

/* AboCom products */
#define USB_DEVICE_ABOCOM_FE2500	0xab02		/* FE2500 10/100 Ethernet */
#define USB_DEVICE_ABOCOM_PCM200	0xab03		/* PCM200 10/100 Ethernet */
#define USB_DEVICE_ABOCOM_FE2000VX	0xab06		/* FE2000VX 10/100 Ethernet (OEM) */
#define USB_DEVICE_ABOCOM_FE2500MX	0xab08		/* FE2500MX 10/100 Ethernet */

/* ACC Products */
#define USB_DEVICE_ACC_2188	0x0000		/* ACCM 2188 VL-USB Bridge */
#define USB_DEVICE_ACC_2051_HB	0x2051		/* 2051 USB Single Chip Solution (host Bridge) */
#define USB_DEVICE_ACC_2051_ISA	0x5842		/* 2051 USB Single Chip Solution (ISA Bridge) */

/* Acard products */
#define USB_DEVICE_ACARD_ATP850U	0x0005		/* ATP850U/UF UDMA IDE Controller */
#define USB_DEVICE_ACARD_ATP860	0x0006		/* ATP860 UDMA IDE Controller */
#define USB_DEVICE_ACARD_ATP860A	0x0007		/* ATP860-A UDMA IDE Controller */
#define USB_DEVICE_ACARD_ATP865	0x0008		/* ATP865 UDMA IDE Controller */
#define USB_DEVICE_ACARD_ATP865A	0x0009		/* ATP865-A UDMA IDE Controller */
#define USB_DEVICE_ACARD_AEC6710	0x8002		/* AEC6710 SCSI */
#define USB_DEVICE_ACARD_AEC6712UW	0x8010		/* AEC6712UW SCSI */
#define USB_DEVICE_ACARD_AEC6712U	0x8020		/* AEC6712U SCSI */
#define USB_DEVICE_ACARD_AEC6712S	0x8030		/* AEC6712S SCSI */
#define USB_DEVICE_ACARD_AEC6710D	0x8040		/* AEC6710D SCSI */
#define USB_DEVICE_ACARD_AEC6715UW	0x8050		/* AEC6715UW SCSI */

/* Accton products */
#define USB_DEVICE_ACCTON_MPX5030	0x1211		/* MPX 5030/5038 Ethernet */
#define USB_DEVICE_ACCTON_EN2242	0x1216		/* EN2242 10/100 Ethernet */

/* Acer products */
#define USB_DEVICE_ACER_M1435	0x1435		/* M1435 VL-USB Bridge */

/* Advantech products */
#define USB_DEVICE_ADVANTECH_USB1600	0x1600		/* USB-16[12]0 serial */
#define USB_DEVICE_ADVANTECH_USB1604	0x1604		/* USB-1604 serial */
#define USB_DEVICE_ADVANTECH_USB1610	0x1610		/* USB-1610 4 port serial */
#define USB_DEVICE_ADVANTECH_USB1612	0x1612		/* USB-1612 4 port serial */
#define USB_DEVICE_ADVANTECH_USB1620	0x1620		/* USB-1620 8 port serial (1-4) */
#define USB_DEVICE_ADVANTECH_USB1620_1	0x16ff		/* USB-1620 8 port serial (5-8) */

/* Acer Labs products */
#define USB_DEVICE_ALI_M1445	0x1445		/* M1445 VL-USB Bridge */
#define USB_DEVICE_ALI_M1449	0x1449		/* M1449 USB-ISA Bridge */
#define USB_DEVICE_ALI_M1451	0x1451		/* M1451 Host-USB Bridge */
#define USB_DEVICE_ALI_M1461	0x1461		/* M1461 Host-USB Bridge */
#define USB_DEVICE_ALI_M1531	0x1531		/* M1531 Host-USB Bridge */
#define USB_DEVICE_ALI_M1533	0x1533		/* M1533 USB-ISA Bridge */
#define USB_DEVICE_ALI_M1541	0x1541		/* M1541 Host-USB Bridge */
#define USB_DEVICE_ALI_M1543	0x1543		/* M1543 USB-ISA Bridge */
#define USB_DEVICE_ALI_M1563	0x1563		/* M1563 USB-ISA Bridge */
#define USB_DEVICE_ALI_M1647	0x1647		/* M1647 Host-USB Bridge */
#define USB_DEVICE_ALI_M1689	0x1689		/* M1689 Host-USB Bridge */
#define USB_DEVICE_ALI_M3309	0x3309		/* M3309 MPEG Decoder */
#define USB_DEVICE_ALI_M4803	0x5215		/* M4803 */
#define USB_DEVICE_ALI_M5257	0x5257		/* M5257 USB Software Modem */
#define USB_DEVICE_ALI_M5229	0x5229		/* M5229 UDMA IDE Controller */
#define USB_DEVICE_ALI_M5237	0x5237		/* M5237 USB 1.1 Host Controller */
#define USB_DEVICE_ALI_M5239	0x5239		/* M5239 USB 2.0 Host Controller */
#define USB_DEVICE_ALI_M5243	0x5243		/* M5243 USB-AGP Bridge */
#define USB_DEVICE_ALI_M5247	0x5247		/* M5247 USB-AGP Bridge */
#define USB_DEVICE_ALI_M5249	0x5249		/* M5249 Hypertransport to USB Bridge */
#define USB_DEVICE_ALI_M5261	0x5261		/* M5261 Tulip Ethernet Controller */
#define USB_DEVICE_ALI_M5288	0x5288		/* M5288 SATA/Raid Controller */
#define USB_DEVICE_ALI_M5451	0x5451		/* M5451 AC-Link Controller Audio Device */
#define USB_DEVICE_ALI_M5453	0x5453		/* M5453 AC-Link Controller Modem Device */
#define USB_DEVICE_ALI_M5455	0x5455		/* M5455 AC-Link Controller Audio Device */
#define USB_DEVICE_ALI_M7101	0x7101		/* M7101 Power Management Controller */

/* Adaptec products */
#define USB_DEVICE_ADP_AIC1160	0x1160		/* AIC-1160 */
#define USB_DEVICE_ADP_AIC7850	0x5078		/* AIC-7850 */
#define USB_DEVICE_ADP_AIC7855	0x5578		/* AIC-7855 */
#define USB_DEVICE_ADP_AIC5900	0x5900		/* AIC-5900 ATM */
#define USB_DEVICE_ADP_AIC5905	0x5905		/* AIC-5905 ATM */
#define USB_DEVICE_ADP_AIC6915	0x6915		/* AIC-6915 10/100 Ethernet */
#define USB_DEVICE_ADP_AIC7860	0x6078		/* AIC-7860 */
#define USB_DEVICE_ADP_APA1480	0x6075		/* APA-1480 Ultra */
#define USB_DEVICE_ADP_2940AU	0x6178		/* AHA-2940A Ultra */
#define USB_DEVICE_ADP_AIC7870	0x7078		/* AIC-7870 */
#define USB_DEVICE_ADP_2940	0x7178		/* AHA-2940 */
#define USB_DEVICE_ADP_3940	0x7278		/* AHA-3940 */
#define USB_DEVICE_ADP_3985	0x7378		/* AHA-3985 */
#define USB_DEVICE_ADP_2944	0x7478		/* AHA-2944 */
#define USB_DEVICE_ADP_AIC7895	0x7895		/* AIC-7895 Ultra */
#define USB_DEVICE_ADP_AIC7880	0x8078		/* AIC-7880 Ultra */
#define USB_DEVICE_ADP_2940U	0x8178		/* AHA-2940 Ultra */
#define USB_DEVICE_ADP_3940U	0x8278		/* AHA-3940 Ultra */
#define USB_DEVICE_ADP_389XU	0x8378		/* AHA-389X Ultra */
#define USB_DEVICE_ADP_2944U	0x8478		/* AHA-2944 Ultra */
#define USB_DEVICE_ADP_2940UP	0x8778		/* AHA-2940 Ultra Pro */

#define USB_DEVICE_ADP2_2940U2	0x0010		/* AHA-2940U2 U2 */
#define USB_DEVICE_ADP2_2930U2	0x0011		/* AHA-2930U2 U2 */
#define USB_DEVICE_ADP2_AIC7890	0x001f		/* AIC-7890/1 U2 */
#define USB_DEVICE_ADP2_3950U2B	0x0050		/* AHA-3950U2B U2 */
#define USB_DEVICE_ADP2_3950U2D	0x0051		/* AHA-3950U2D U2 */
#define USB_DEVICE_ADP2_AIC7896	0x005f		/* AIC-7896/7 U2 */
#define USB_DEVICE_ADP2_AIC7892A	0x0080		/* AIC-7892A U160 */
#define USB_DEVICE_ADP2_AIC7892B	0x0081		/* AIC-7892B U160 */
#define USB_DEVICE_ADP2_AIC7892D	0x0083		/* AIC-7892D U160 */
#define USB_DEVICE_ADP2_AIC7892P	0x008f		/* AIC-7892P U160 */
#define USB_DEVICE_ADP2_AIC7899A	0x00c0		/* AIC-7899A U160 */
#define USB_DEVICE_ADP2_AIC7899B	0x00c1		/* AIC-7899B U160 */
#define USB_DEVICE_ADP2_AIC7899D	0x00c3		/* AIC-7899D U160 */
#define USB_DEVICE_ADP2_AIC7899F	0x00c5		/* AIC-7899F RAID */
#define USB_DEVICE_ADP2_AIC7899P	0x00cf		/* AIC-7899P U160 */
#define USB_DEVICE_ADP2_1420SA	0x0241		/* RAID 1420SA */
#define USB_DEVICE_ADP2_1430SA	0x0243		/* RAID 1430SA */
#define USB_DEVICE_ADP2_AAC2622	0x0282		/* AAC-2622 */
#define USB_DEVICE_ADP2_ASR2200S	0x0285		/* ASR-2200S */
#define USB_DEVICE_ADP2_ASR2120S	0x0286		/* ASR-2120S */
#define USB_DEVICE_ADP2_ASR2200S_SUB2M	0x0287		/* ASR-2200S */
#define USB_DEVICE_ADP2_ASR2410SA	0x0290		/* ASR-2410SA */
#define USB_DEVICE_ADP2_AAR2810SA	0x0292		/* AAR-2810SA */
#define USB_DEVICE_ADP2_3405	0x02bb		/* RAID 3405 */
#define USB_DEVICE_ADP2_3805	0x02bc		/* RAID 3805 */
#define USB_DEVICE_ADP2_2405	0x02d5		/* RAID 2405 */
#define USB_DEVICE_ADP2_AAC364	0x0364		/* AAC-364 */
#define USB_DEVICE_ADP2_ASR5400S	0x0365		/* ASR-5400S */
#define USB_DEVICE_ADP2_PERC_2QC	0x1364		/* Dell PERC 2/QC */
/* XXX guess */
#define USB_DEVICE_ADP2_PERC_3QC	0x1365		/* Dell PERC 3/QC */
#define USB_DEVICE_ADP2_HP_M110_G2	0x3227		/* HP M110 G2 / ASR-2610SA */
#define USB_DEVICE_ADP2_SERVERAID	0x0250		/* ServeRAID 6/7 (marco) */

/* Addtron Products */
#define USB_DEVICE_ADDTRON_8139	0x1360		/* 8139 Ethernet */
#define USB_DEVICE_ADDTRON_RHINEII	0x1320		/* Rhine II 10/100 Ethernet */

/* ADMtek products */
#define USB_DEVICE_ADMTEK_AL981	0x0981		/* AL981 (Comet) 10/100 Ethernet */
#define USB_DEVICE_ADMTEK_AN983	0x0985		/* AN983 (Centaur-P) 10/100 Ethernet */
#define USB_DEVICE_ADMTEK_AN985	0x1985		/* AN985 (Centaur-C) 10/100 Ethernet */
#define USB_DEVICE_ADMTEK_ADM5120	0x5120		/* Infineon ADM5120 USB Host Bridge */
#define USB_DEVICE_ADMTEK_ADM8211	0x8201		/* ADM8211 11Mbps 802.11b WLAN */
#define USB_DEVICE_ADMTEK_ADM9511	0x9511		/* ADM9511 (Centaur-II) 10/100 Ethernet */
#define USB_DEVICE_ADMTEK_ADM9513	0x9513		/* ADM9513 (Centaur-II) 10/100 Ethernet */

/* Advanced System Products */
#define USB_DEVICE_ADVSYS_1200A	0x1100
#define USB_DEVICE_ADVSYS_1200B	0x1200
#define USB_DEVICE_ADVSYS_ULTRA	0x1300		/* ABP-930/40UA */
#define USB_DEVICE_ADVSYS_WIDE	0x2300		/* ABP-940UW */
#define USB_DEVICE_ADVSYS_U2W	0x2500		/* ASB-3940U2W */
#define USB_DEVICE_ADVSYS_U3W	0x2700		/* ASB-3940U3W */

/* Agilent Technologies Products */
#define USB_DEVICE_AGILENT_TACHYON_DX2	0x0100		/* Tachyon DX2 FC Controller */

/* Aironet Wireless Communicasions products */
#define USB_DEVICE_AIRONET_PC4xxx	0x0001		/* PC4500/PC4800 Wireless LAN Adapter */
#define USB_DEVICE_AIRONET_USB350	0x0350		/* USB350 Wireless LAN Adapter */
#define USB_DEVICE_AIRONET_MPI350	0xa504		/* MPI350 Mini-USB Wireless LAN Adapter */
#define USB_DEVICE_AIRONET_PC4500	0x4500		/* PC4500 Wireless LAN Adapter */
#define USB_DEVICE_AIRONET_PC4800	0x4800		/* PC4800 Wireless LAN Adapter */

/* Alacritech products */
#define USB_DEVICE_ALACRITECH_SES1001T	0x0005		/* SES1001T iSCSI Accelerator */

/* Alliance products */
#define USB_DEVICE_ALLIANCE_AT24	0x6424		/* AT24 */
#define USB_DEVICE_ALLIANCE_AT25	0x643d		/* AT25 */

/* Alteon products */
#define USB_DEVICE_ALTEON_ACENIC	0x0001		/* ACEnic 1000baseSX Ethernet */
#define USB_DEVICE_ALTEON_ACENIC_COPPER	0x0002		/* ACEnic 1000baseT Ethernet */
#define USB_DEVICE_ALTEON_BCM5700	0x0003		/* ACEnic BCM5700 10/100/1000 Ethernet */
#define USB_DEVICE_ALTEON_BCM5701	0x0004		/* ACEnic BCM5701 10/100/1000 Ethernet */

/* Altera products */
#define USB_DEVICE_ALTERA_EP4CGX15BF14C8N	0x4c15		/* EP4CGX15BF14C8N */

/* Altima products */
#define USB_DEVICE_ALTIMA_AC1000	0x03e8		/* AC1000 Gigabit Ethernet */
#define USB_DEVICE_ALTIMA_AC1001	0x03e9		/* AC1001 Gigabit Ethernet */
#define USB_DEVICE_ALTIMA_AC9100	0x03ea		/* AC9100 Gigabit Ethernet */
#define USB_DEVICE_ALTIMA_AC1003	0x03eb		/* AC1003 Gigabit Ethernet */

/* AMD products */
#define USB_DEVICE_AMD_AMD64_HT	0x1100		/* K8 AMD64 HyperTransport Configuration */
#define USB_DEVICE_AMD_AMD64_ADDR	0x1101		/* K8 AMD64 Address Map Configuration */
#define USB_DEVICE_AMD_AMD64_DRAM	0x1102		/* K8 AMD64 DRAM Configuration */
#define USB_DEVICE_AMD_AMD64_MISC	0x1103		/* K8 AMD64 Miscellaneous Configuration */
#define USB_DEVICE_AMD_AMD64_F10_HT	0x1200		/* AMD64 Family10h HyperTransport Configuration */
#define USB_DEVICE_AMD_AMD64_F10_ADDR	0x1201		/* AMD64 Family10h Address Map Configuration */
#define USB_DEVICE_AMD_AMD64_F10_DRAM	0x1202		/* AMD64 Family10h DRAM Configuration */
#define USB_DEVICE_AMD_AMD64_F10_MISC	0x1203		/* AMD64 Family10h Miscellaneous Configuration */
#define USB_DEVICE_AMD_AMD64_F10_LINK	0x1204		/* AMD64 Family10h Link Configuration */
#define USB_DEVICE_AMD_AMD64_F11_HT	0x1300		/* AMD64 Family11h HyperTransport Configuration */
#define USB_DEVICE_AMD_AMD64_F11_ADDR	0x1301		/* AMD64 Family11h Address Map Configuration */
#define USB_DEVICE_AMD_AMD64_F11_DRAM	0x1302		/* AMD64 Family11h DRAM Configuration */
#define USB_DEVICE_AMD_AMD64_F11_MISC	0x1303		/* AMD64 Family11h Miscellaneous Configuration */
#define USB_DEVICE_AMD_AMD64_F11_LINK	0x1304		/* AMD64 Family11h Link Configuration */
#define USB_DEVICE_AMD_F14_RC	0x1510		/* Family14h Root Complex */
#define USB_DEVICE_AMD_F15_HT	0x1600		/* Family15h HyperTransport Configuration */
#define USB_DEVICE_AMD_F15_ADDR	0x1601		/* Family15h Address Map Configuration */
#define USB_DEVICE_AMD_F15_DRAM	0x1602		/* Family15h DRAM Configuration */
#define USB_DEVICE_AMD_F15_MISC	0x1603		/* Family15h Miscellaneous Configuration */
#define USB_DEVICE_AMD_F15_LINK	0x1604		/* Family15h Link Configuration */
#define USB_DEVICE_AMD_F15_NB	0x1605		/* Family15h North Bridge Configuration */
#define USB_DEVICE_AMD_F14_HT	0x1700		/* Family12h/14h HyperTransport Configuration */
#define USB_DEVICE_AMD_F14_ADDR	0x1701		/* Family12h/14h Address Map Configuration */
#define USB_DEVICE_AMD_F14_DRAM	0x1702		/* Family12h/14h DRAM Configuration */
#define USB_DEVICE_AMD_F14_NB	0x1703		/* Family12h/14h North Bridge Configuration */
#define USB_DEVICE_AMD_F14_CSTATE	0x1704		/* Family12h/14h CPU C-state Configuration */
#define USB_DEVICE_AMD_F12_RC	0x1705		/* Family12h Root Complex */
#define USB_DEVICE_AMD_F12_GPP0	0x1709		/* Family12h GPP0 Root Port */
#define USB_DEVICE_AMD_F14_MISC	0x1716		/* Family12h/14h Misc. Configuration */
#define USB_DEVICE_AMD_F14_HB18	0x1718		/* Family12h/14h Host Bridge */
#define USB_DEVICE_AMD_F14_HB19	0x1719		/* Family12h/14h Host Bridge */
#define USB_DEVICE_AMD_PCNET_USB	0x2000		/* PCnet-USB Ethernet */
#define USB_DEVICE_AMD_PCNET_HOME	0x2001		/* PCnet-Home HomePNA Ethernet */
#define USB_DEVICE_AMD_AM_1771_MBW	0x2003		/* Alchemy AM 1771 MBW */
#define USB_DEVICE_AMD_PCSCSI_USB	0x2020		/* PCscsi-USB SCSI */
#define USB_DEVICE_AMD_GEODELX_PCHB	0x2080		/* Geode LX Host-USB Bridge */
#define USB_DEVICE_AMD_GEODELX_VGA	0x2081		/* Geode LX VGA Controller */
#define USB_DEVICE_AMD_GEODELX_AES	0x2082		/* Geode LX AES Security Block */
#define USB_DEVICE_AMD_CS5536_USBSB	0x208f		/* CS5536 GeodeLink USB South Bridge */
#define USB_DEVICE_AMD_CS5536_USBB	0x2090		/* CS5536 USB-ISA Bridge */
#define USB_DEVICE_AMD_CS5536_FLASH	0x2091		/* CS5536 Flash */
#define USB_DEVICE_AMD_CS5536_AUDIO	0x2093		/* CS5536 Audio */
#define USB_DEVICE_AMD_CS5536_OHCI	0x2094		/* CS5536 OHCI USB Controller */
#define USB_DEVICE_AMD_CS5536_EHCI	0x2095		/* CS5536 EHCI USB Controller */
#define USB_DEVICE_AMD_CS5536_UDC	0x2096		/* CS5536 UDC */
#define USB_DEVICE_AMD_CS5536_UOC	0x2097		/* CS5536 UOC */
#define USB_DEVICE_AMD_CS5536_IDE	0x209a		/* CS5536 IDE Controller */
#define USB_DEVICE_AMD_SC520_SC	0x3000		/* Elan SC520 System Controller */
#define USB_DEVICE_AMD_SC751_SC	0x7006		/* AMD751 System Controller */
#define USB_DEVICE_AMD_SC751_PPB	0x7007		/* AMD751 USB-USB Bridge */
#define USB_DEVICE_AMD_IGR4_AGP	0x700a		/* AMD IGR4 AGP Bridge */
#define USB_DEVICE_AMD_IGR4_PPB	0x700b		/* AMD IGR4 USB-USB Bridge */
#define USB_DEVICE_AMD_SC762_NB	0x700c		/* AMD762 North Bridge */
#define USB_DEVICE_AMD_SC762_PPB	0x700d		/* AMD762 AGP Bridge */
#define USB_DEVICE_AMD_SC761_SC	0x700e		/* AMD761 System Controller */
#define USB_DEVICE_AMD_SC761_PPB	0x700f		/* AMD761 USB-USB Bridge */
#define USB_DEVICE_AMD_PBC755_ISA	0x7400		/* AMD755 USB-ISA Bridge */
#define USB_DEVICE_AMD_PBC755_IDE	0x7401		/* AMD755 IDE Controller */
#define USB_DEVICE_AMD_PBC755_PMC	0x7403		/* AMD755 ACPI Controller */
#define USB_DEVICE_AMD_PBC755_USB	0x7404		/* AMD755 USB Host Controller */
#define USB_DEVICE_AMD_PBC756_ISA	0x7408		/* AMD756 USB-ISA Bridge */
#define USB_DEVICE_AMD_PBC756_IDE	0x7409		/* AMD756 IDE Controller */
#define USB_DEVICE_AMD_PBC756_PMC	0x740b		/* AMD756 Power Management Controller */
#define USB_DEVICE_AMD_PBC756_USB	0x740c		/* AMD756 USB Host Controller */
#define USB_DEVICE_AMD_PBC766_ISA	0x7410		/* AMD766 South Bridge */
#define USB_DEVICE_AMD_PBC766_IDE	0x7411		/* AMD766 IDE Controller */
#define USB_DEVICE_AMD_PBC766_PMC	0x7413		/* AMD766 Power Management Controller */
#define USB_DEVICE_AMD_PBC766_USB	0x7414		/* AMD766 USB Host Controller */
#define USB_DEVICE_AMD_PBC768_ISA	0x7440		/* AMD768 USB-ISA/LPC Bridge */
#define USB_DEVICE_AMD_PBC768_IDE	0x7441		/* AMD768 EIDE Controller */
#define USB_DEVICE_AMD_PBC768_PMC	0x7443		/* AMD768 Power Management Controller */
#define USB_DEVICE_AMD_PBC768_AC	0x7445		/* AMD768 AC97 Audio */
#define USB_DEVICE_AMD_PBC768_MD	0x7446		/* AMD768 AC97 Modem */
#define USB_DEVICE_AMD_PBC768_PPB	0x7448		/* AMD768 USB-USB Bridge */
#define USB_DEVICE_AMD_PBC768_USB	0x7449		/* AMD768 USB Controller */
#define USB_DEVICE_AMD_USBX8131_PPB	0x7450		/* AMD8131 USB-X Tunnel */
#define USB_DEVICE_AMD_USBX8131_APIC	0x7451		/* AMD8131 IO Apic */
#define USB_DEVICE_AMD_AGP8151_DEV	0x7454		/* AMD8151 AGP Device */
#define USB_DEVICE_AMD_AGP8151_PPB	0x7455		/* AMD8151 AGP Bridge */
#define USB_DEVICE_AMD_USBX_PPB	0x7458		/* AMD8123 USB-X Bridge */
#define USB_DEVICE_AMD_USBX_APIC	0x7459		/* AMD8132 USB-X IOAPIC */
#define USB_DEVICE_AMD_PBC8111	0x7460		/* AMD8111 I/O Hub */
#define USB_DEVICE_AMD_PBC8111_USB_7461	0x7461		/* AMD8111 7461 USB Host Controller */
#define USB_DEVICE_AMD_PBC8111_ETHER	0x7462		/* AMD8111 Ethernet */
#define USB_DEVICE_AMD_PBC8111_USB	0x7464		/* AMD8111 USB Host Controller */
#define USB_DEVICE_AMD_PBC8111_LPC	0x7468		/* AMD8111 LPC Controller */
#define USB_DEVICE_AMD_PBC8111_IDE	0x7469		/* AMD8111 IDE Controller */
#define USB_DEVICE_AMD_PBC8111_SMB	0x746a		/* AMD8111 SMBus Controller */
#define USB_DEVICE_AMD_PBC8111_ACPI	0x746b		/* AMD8111 ACPI Controller */
#define USB_DEVICE_AMD_PBC8111_AC	0x746d		/* AMD8111 AC97 Audio */
#define USB_DEVICE_AMD_PBC8111_MC97	0x746e		/* AMD8111 MC97 Modem */
#define USB_DEVICE_AMD_PBC8111_AC_756b	0x756b		/* AMD8111 756b ACPI Controller */
#define USB_DEVICE_AMD_HUDSON_SATA	0x7800		/* Hudson SATA Controller */
#define USB_DEVICE_AMD_HUDSON_SATA_AHCI	0x7801		/* Hudson AHCI SATA Controller */
#define USB_DEVICE_AMD_HUDSON_SDHC	0x7806		/* Hudson SD Flash Controller */
#define USB_DEVICE_AMD_HUDSON_OHCI	0x7807		/* Hudson USB OHCI Controller */
#define USB_DEVICE_AMD_HUDSON_EHCI	0x7808		/* Hudson USB EHCI Controller */
#define USB_DEVICE_AMD_HUDSON_OHCI_2	0x7809		/* Hudson USB OHCI Controller */
#define USB_DEVICE_AMD_HUDSON_SMB	0x780b		/* Hudson SMBus Controller */
#define USB_DEVICE_AMD_HUDSON_IDE	0x780c		/* Hudson IDE Controller */
#define USB_DEVICE_AMD_HUDSON_HDAUDIO	0x780d		/* Hudson HD Audio Controller */
#define USB_DEVICE_AMD_HUDSON_LPC	0x780e		/* Hudson LPC Bridge */
#define USB_DEVICE_AMD_HUDSON_USB	0x780f		/* Hudson USB Bridge */
#define USB_DEVICE_AMD_HUDSON_XHCI	0x7812		/* Hudson USB xHCI Controller */
#define USB_DEVICE_AMD_RS780_HB	0x9600		/* RS780 Host Bridge */
#define USB_DEVICE_AMD_RS880_HB	0x9601		/* RS785/RS880 Host Bridge */
#define USB_DEVICE_AMD_RS780_PPB_GFX	0x9602		/* RS780/RS880 USB-USB Bridge (int gfx) */
#define USB_DEVICE_AMD_RS780_PPB_GFX0	0x9603		/* RS780 USB-USB Bridge (ext gfx port 0) */
#define USB_DEVICE_AMD_RS780_PPB0	0x9604		/* RS780/RS880 USB-USBE Bridge (port 0) */
#define USB_DEVICE_AMD_RS780_PPB1	0x9605		/* RS780/RS880 USB-USBE Bridge (port 1) */
#define USB_DEVICE_AMD_RS780_PPB2	0x9606		/* RS780 USB-USBE Bridge (port 2) */
#define USB_DEVICE_AMD_RS780_PPB3	0x9607		/* RS780 USB-USBE Bridge (port 3) */
#define USB_DEVICE_AMD_RS780_PPB4	0x9608		/* RS780/RS880 USB-USBE Bridge (port 4) */
#define USB_DEVICE_AMD_RS780_PPB5	0x9609		/* RS780/RS880 USB-USBE Bridge (port 5) */
#define USB_DEVICE_AMD_RS780_PPB6	0x960a		/* RS780 USB-USBE Bridge (NB-SB link) */
#define USB_DEVICE_AMD_RS780_PPB7	0x960b		/* RS780 USB-USBE Bridge (ext gfx port 1) */

/* American Megatrends products */
#define USB_DEVICE_AMI_MEGARAID	0x9010		/* MegaRAID */
#define USB_DEVICE_AMI_MEGARAID2	0x9060		/* MegaRAID 2 */
#define USB_DEVICE_AMI_MEGARAID3	0x1960		/* MegaRAID 3 */

/* Analog Devices products */
#define USB_DEVICE_ANALOG_AD1889	0x1889		/* AD1889 USB SoundMAX Controller */
#define USB_DEVICE_ANALOG_SAFENET	0x2f44		/* SafeNet Crypto Accelerator ADSP-2141 */

/* Antares Microsystems products */
#define USB_DEVICE_ANTARES_TC9021	0x1021		/* Antares Gigabit Ethernet */

/* Apple products */
#define USB_DEVICE_APPLE_BANDIT	0x0001		/* Bandit Host-USB Bridge */
#define USB_DEVICE_APPLE_GC	0x0002		/* Grand Central I/O Controller */
#define USB_DEVICE_APPLE_CONTROL	0x0003		/* Control */
#define USB_DEVICE_APPLE_PLANB	0x0004		/* PlanB */
#define USB_DEVICE_APPLE_OHARE	0x0007		/* OHare I/O Controller */
#define USB_DEVICE_APPLE_BANDIT2	0x0008		/* Bandit Host-USB Bridge */
#define USB_DEVICE_APPLE_HEATHROW	0x0010		/* Heathrow I/O Controller */
#define USB_DEVICE_APPLE_PADDINGTON	0x0017		/* Paddington I/O Controller */
#define USB_DEVICE_APPLE_PBG3_FW	0x0018		/* PowerBook G3 Firewire */
#define USB_DEVICE_APPLE_KEYLARGO_USB	0x0019		/* KeyLargo USB Controller */
#define USB_DEVICE_APPLE_UNINORTH1	0x001e		/* UniNorth Host-USB Bridge */
#define USB_DEVICE_APPLE_UNINORTH2	0x001f		/* UniNorth Host-USB Bridge */
#define USB_DEVICE_APPLE_UNINORTH_AGP	0x0020		/* UniNorth AGP Interface */
#define USB_DEVICE_APPLE_GMAC	0x0021		/* GMAC Ethernet */
#define USB_DEVICE_APPLE_KEYLARGO	0x0022		/* KeyLargo I/O Controller */
#define USB_DEVICE_APPLE_GMAC2	0x0024		/* GMAC Ethernet */
#define USB_DEVICE_APPLE_PANGEA_MACIO	0x0025		/* Pangea I/O Controller */
#define USB_DEVICE_APPLE_PANGEA_USB	0x0026		/* Pangea USB Controller */
#define USB_DEVICE_APPLE_PANGEA_AGP	0x0027		/* Pangea AGP Interface */
#define USB_DEVICE_APPLE_PANGEA_USB1	0x0028		/* Pangea Host-USB Bridge */
#define USB_DEVICE_APPLE_PANGEA_USB2	0x0029		/* Pangea Host-USB Bridge */
#define USB_DEVICE_APPLE_UNINORTH_AGP2	0x002d		/* UniNorth AGP Interface */
#define USB_DEVICE_APPLE_UNINORTH3	0x002e		/* UniNorth Host-USB Bridge */
#define USB_DEVICE_APPLE_UNINORTH4	0x002f		/* UniNorth Host-USB Bridge */
#define USB_DEVICE_APPLE_PANGEA_FW	0x0030		/* Pangea Firewire */
#define USB_DEVICE_APPLE_UNINORTH_FW	0x0031		/* UniNorth Firewire */
#define USB_DEVICE_APPLE_GMAC3	0x0032		/* GMAC Ethernet */
#define USB_DEVICE_APPLE_UNINORTH_ATA	0x0033		/* UniNorth ATA/100 Controller */
#define USB_DEVICE_APPLE_UNINORTH_AGP3	0x0034		/* UniNorth AGP Bridge */
#define USB_DEVICE_APPLE_UNINORTH5	0x0035		/* UniNorth Host-USB Bridge */
#define USB_DEVICE_APPLE_UNINORTH6	0x0036		/* UniNorth Host-USB Bridge */
#define USB_DEVICE_APPLE_KAUAI	0x003b		/* Kauai ATA Controller */
#define USB_DEVICE_APPLE_INTREPID	0x003e		/* Intrepid I/O Controller */
#define USB_DEVICE_APPLE_INTREPID_USB	0x003f		/* Intrepid USB Controller */
#define USB_DEVICE_APPLE_K2_USB	0x0040		/* K2 USB Controller */
#define USB_DEVICE_APPLE_K2	0x0041		/* K2 MAC-IO Controller */
#define USB_DEVICE_APPLE_K2_FW	0x0042		/* K2 Firewire */
#define USB_DEVICE_APPLE_K2_UATA	0x0043		/* K2 UATA Controller */
#define USB_DEVICE_APPLE_U3_PPB1	0x0045		/* U3 USB-USB Bridge */
#define USB_DEVICE_APPLE_U3_PPB2	0x0046		/* U3 USB-USB Bridge */
#define USB_DEVICE_APPLE_U3_PPB3	0x0047		/* U3 USB-USB Bridge */
#define USB_DEVICE_APPLE_U3_PPB4	0x0048		/* U3 USB-USB Bridge */
#define USB_DEVICE_APPLE_U3_PPB5	0x0049		/* U3 USB-USB Bridge */
#define USB_DEVICE_APPLE_U3_AGP	0x004b		/* U3 AGP Interface */
#define USB_DEVICE_APPLE_K2_GMAC	0x004c		/* GMAC Ethernet */
#define USB_DEVICE_APPLE_SHASTA	0x004f		/* Shasta */
#define USB_DEVICE_APPLE_SHASTA_ATA	0x0050		/* Shasta ATA */
#define USB_DEVICE_APPLE_SHASTA_GMAC	0x0051		/* Shasta GMAC */
#define USB_DEVICE_APPLE_SHASTA_FW	0x0052		/* Shasta Firewire */
#define USB_DEVICE_APPLE_SHASTA_USB1	0x0053		/* Shasta USB */
#define USB_DEVICE_APPLE_SHASTA_USB2	0x0054		/* Shasta USB */
#define USB_DEVICE_APPLE_SHASTA_USB3	0x0055		/* Shasta USB */
#define USB_DEVICE_APPLE_SHASTA_HT	0x0056		/* Shasta HyperTransport */
#define USB_DEVICE_APPLE_INTREPID2_AGP	0x0066		/* Intrepid 2 AGP */
#define USB_DEVICE_APPLE_INTREPID2_USB1	0x0067		/* Intrepid 2 USB */
#define USB_DEVICE_APPLE_INTREPID2_USB2	0x0068		/* Intrepid 2 USB */
#define USB_DEVICE_APPLE_INTREPID2_ATA	0x0069		/* Intrepid 2 ATA */
#define USB_DEVICE_APPLE_INTREPID2_FW	0x006a		/* Intrepid 2 FireWire */
#define USB_DEVICE_APPLE_INTREPID2_GMAC	0x006b		/* Intrepid 2 GMAC */
#define USB_DEVICE_APPLE_BCM5701	0x1645		/* BCM5701 */

/* ARC Logic products */
#define USB_DEVICE_ARC_1000PV	0xa091		/* 1000PV */
#define USB_DEVICE_ARC_2000PV	0xa099		/* 2000PV */
#define USB_DEVICE_ARC_2000MT	0xa0a1		/* 2000MT */

/* Areca products */
#define USB_DEVICE_ARECA_ARC1110	0x1110		/* ARC-1110 */
#define USB_DEVICE_ARECA_ARC1120	0x1120		/* ARC-1120 */
#define USB_DEVICE_ARECA_ARC1130	0x1130		/* ARC-1130 */
#define USB_DEVICE_ARECA_ARC1160	0x1160		/* ARC-1160 */
#define USB_DEVICE_ARECA_ARC1170	0x1170		/* ARC-1170 */
#define USB_DEVICE_ARECA_ARC1200	0x1200		/* ARC-1200 */
#define USB_DEVICE_ARECA_ARC1200_B	0x1201		/* ARC-1200 rev B */
#define USB_DEVICE_ARECA_ARC1202	0x1202		/* ARC-1202 */
#define USB_DEVICE_ARECA_ARC1210	0x1210		/* ARC-1210 */
#define USB_DEVICE_ARECA_ARC1220	0x1220		/* ARC-1220 */
#define USB_DEVICE_ARECA_ARC1230	0x1230		/* ARC-1230 */
#define USB_DEVICE_ARECA_ARC1260	0x1260		/* ARC-1260 */
#define USB_DEVICE_ARECA_ARC1270	0x1270		/* ARC-1270 */
#define USB_DEVICE_ARECA_ARC1280	0x1280		/* ARC-1280 */
#define USB_DEVICE_ARECA_ARC1380	0x1380		/* ARC-1380 */
#define USB_DEVICE_ARECA_ARC1381	0x1381		/* ARC-1381 */
#define USB_DEVICE_ARECA_ARC1680	0x1680		/* ARC-1680 */
#define USB_DEVICE_ARECA_ARC1681	0x1681		/* ARC-1681 */

/* ASIX Electronics products */
#define USB_DEVICE_ASIX_AX88140A	0x1400		/* AX88140A 10/100 Ethernet */

/* ASMedia products */
#define USB_DEVICE_ASMEDIA_ASM1061_01	0x0601		/* ASM1061 AHCI SATA III Controller */
#define USB_DEVICE_ASMEDIA_ASM1061_02	0x0602		/* ASM1061 AHCI SATA III Controller */
#define USB_DEVICE_ASMEDIA_ASM1061_11	0x0611		/* ASM1061 AHCI SATA III Controller */
#define USB_DEVICE_ASMEDIA_ASM1061_12	0x0612		/* ASM1061 AHCI SATA III Controller */
#define USB_DEVICE_ASMEDIA_ASM1042	0x1042		/* ASM1042 xHCI USB 3.0 */

/* Asustek products */
#define USB_DEVICE_ASUSTEK_HFCUSB	0x0675		/* ISDN */

/* Attansic Technology Corp. */
#define USB_DEVICE_ATTANSIC_ETHERNET_L1E	0x1026		/* L1E Gigabit Ethernet Adapter */
#define USB_DEVICE_ATTANSIC_ETHERNET_GIGA	0x1048		/* L1 Gigabit Ethernet Adapter */
#define USB_DEVICE_ATTANSIC_AR8132	0x1062		/* AR8132 Fast Ethernet Adapter */
#define USB_DEVICE_ATTANSIC_AR8131	0x1063		/* AR8131 Gigabit Ethernet Adapter */
#define USB_DEVICE_ATTANSIC_AR8151	0x1073		/* AR8151 v1.0 Gigabit Ethernet Adapter */
#define USB_DEVICE_ATTANSIC_AR8151_V2	0x1083		/* AR8151 v2.0 Gigabit Ethernet Adapter */
#define USB_DEVICE_ATTANSIC_AR8162	0x1090		/* AR8162 */
#define USB_DEVICE_ATTANSIC_AR8161	0x1091		/* AR8161 */
#define USB_DEVICE_ATTANSIC_AR8172	0x10a0		/* AR8172 */
#define USB_DEVICE_ATTANSIC_AR8171	0x10a1		/* AR8171 */
#define USB_DEVICE_ATTANSIC_ETHERNET_100	0x2048		/* L2 100 Mbit Ethernet Adapter */
#define USB_DEVICE_ATTANSIC_AR8152_B	0x2060		/* AR8152 v1.1 Fast Ethernet Adapter */
#define USB_DEVICE_ATTANSIC_AR8152_B2	0x2062		/* AR8152 v2.0 Fast Ethernet Adapter */

/* ATI products */
/* See http://www.x.org/wiki/Radeon%20ASICs */
#define USB_DEVICE_ATI_RADEON_WRESTLER_HDMI	0x1314		/* Wrestler HDMI Audio */
#define USB_DEVICE_ATI_RADEON_BEAVERCREEK_HDMI	0x1714		/* BeaverCreek HDMI Audio */
#define USB_DEVICE_ATI_RADEON_RV380_3150	0x3150		/* Radeon Mobility X600 (M24) 3150 */
#define USB_DEVICE_ATI_RADEON_RV380_3154	0x3154		/* FireGL M24 GL 3154 */
#define USB_DEVICE_ATI_RADEON_RV380_3E50	0x3e50		/* Radeon X600 (RV380) 3E50 */
#define USB_DEVICE_ATI_RADEON_RV380_3E54	0x3e54		/* FireGL V3200 (RV380) 3E54 */
#define USB_DEVICE_ATI_RADEON_RS100_4136	0x4136		/* Radeon IGP320 (A3) 4136 */
#define USB_DEVICE_ATI_RADEON_RS200_A7	0x4137		/* Radeon IGP330/340/350 (A4) 4137 */
#define USB_DEVICE_ATI_RADEON_R300_AD	0x4144		/* Radeon 9500 AD */
#define USB_DEVICE_ATI_RADEON_R300_AE	0x4145		/* Radeon 9500 AE */
#define USB_DEVICE_ATI_RADEON_R300_AF	0x4146		/* Radeon 9600TX AF */
#define USB_DEVICE_ATI_RADEON_R300_AG	0x4147		/* FireGL Z1 AG */
#define USB_DEVICE_ATI_RADEON_R350_AH	0x4148		/* Radeon 9800SE AH */
#define USB_DEVICE_ATI_RADEON_R350_AI	0x4149		/* Radeon 9800 AI */
#define USB_DEVICE_ATI_RADEON_R350_AJ	0x414a		/* Radeon 9800 AJ */
#define USB_DEVICE_ATI_RADEON_R350_AK	0x414b		/* FireGL X2 AK */
#define USB_DEVICE_ATI_RADEON_RV350_AP	0x4150		/* Radeon 9600 AP */
#define USB_DEVICE_ATI_RADEON_RV350_AQ	0x4151		/* Radeon 9600SE AQ */
#define USB_DEVICE_ATI_RADEON_RV360_AR	0x4152		/* Radeon 9600XT AR */
#define USB_DEVICE_ATI_RADEON_RV350_AS	0x4153		/* Radeon 9600 AS */
#define USB_DEVICE_ATI_RADEON_RV350_AT	0x4154		/* FireGL T2 AT */
/* RV350 and RV360 FireFL T2 have same USB id */
#define USB_DEVICE_ATI_RADEON_RV350_AV	0x4154		/* FireGL RV360 AV */
#define USB_DEVICE_ATI_MACH32	0x4158		/* Mach32 */
#define USB_DEVICE_ATI_RADEON_9600_LE_S	0x4171		/* Radeon 9600 LE Secondary */
#define USB_DEVICE_ATI_RADEON_9600_XT_S	0x4172		/* Radeon 9600 XT Secondary */
#define USB_DEVICE_ATI_RADEON_RS250_B7	0x4237		/* Radeon 7000 IGP (A4+) */
#define USB_DEVICE_ATI_RADEON_R200_BB	0x4242		/* Radeon 8500 AIW BB */
#define USB_DEVICE_ATI_RADEON_R200_BC	0x4243		/* Radeon 8500 AIW BC */
#define USB_DEVICE_ATI_RADEON_RS100_4336	0x4336		/* Radeon IGP320M (U1) 4336 */
#define USB_DEVICE_ATI_RADEON_RS200_4337	0x4337		/* Radeon IGP330M/340M/350M (U2) 4337 */
#define USB_DEVICE_ATI_IXP_AUDIO_200	0x4341		/* IXP AC'97 Audio Controller */
#define USB_DEVICE_ATI_SB200_PPB	0x4342		/* SB200 USB-USB Bridge */
#define USB_DEVICE_ATI_SB200_EHCI	0x4345		/* SB200 USB2 Host Controller */
#define USB_DEVICE_ATI_SB200_OHCI_1	0x4347		/* SB200 USB Host Controller */
#define USB_DEVICE_ATI_SB200_OHCI_2	0x4348		/* SB200 USB Host Controller */
#define USB_DEVICE_ATI_IXP_IDE_200	0x4349		/* SB200 IXP IDE Controller */
#define USB_DEVICE_ATI_SB200_ISA	0x434c		/* SB200 USB-ISA Bridge */
#define USB_DEVICE_ATI_SB200_MODEM	0x434d		/* SB200 Modem */
#define USB_DEVICE_ATI_SB200_SMB	0x4353		/* SB200 SMBus Controller */
#define USB_DEVICE_ATI_IXP_AUDIO_300	0x4361		/* IXP AC'97 Audio Controller */
#define USB_DEVICE_ATI_SB300_SMB	0x4363		/* SB300 SMBus Controller */
#define USB_DEVICE_ATI_IXP_IDE_300	0x4369		/* SB300 IXP IDE Controller */
#define USB_DEVICE_ATI_IXP_SATA_300	0x436e		/* IXP300 SATA Controller */
#define USB_DEVICE_ATI_IXP_AUDIO_400	0x4370		/* IXP AC'97 Audio Controller */
#define USB_DEVICE_ATI_SB400_PPB	0x4371		/* SB400 USB-USB Bridge */
#define USB_DEVICE_ATI_SB400_SMB	0x4372		/* SB400 SMBus Controller */
#define USB_DEVICE_ATI_SB400_EHCI	0x4373		/* SB400 USB2 Host Controller */
#define USB_DEVICE_ATI_SB400_OHCI_1	0x4374		/* SB400 USB Host Controller */
#define USB_DEVICE_ATI_SB400_OHCI_2	0x4375		/* SB400 USB Host Controller */
#define USB_DEVICE_ATI_IXP_IDE_400	0x4376		/* SB400 IXP IDE Controller */
#define USB_DEVICE_ATI_SB400_ISA	0x4377		/* SB400 USB-ISA Bridge */
#define USB_DEVICE_ATI_SB400_MODEM	0x4378		/* SB400 Modem */
#define USB_DEVICE_ATI_SB400_SATA_1	0x4379		/* SB400 SATA Controller */
#define USB_DEVICE_ATI_SB400_SATA_2	0x437a		/* SB400 SATA Controller */
#define USB_DEVICE_ATI_SB600_SATA_1	0x4380		/* SB600 SATA Controller */
#define USB_DEVICE_ATI_SB600_SATA_2	0x4381		/* SB600 SATA Controller */
#define USB_DEVICE_ATI_SB600_AC97_AUDIO	0x4382		/* SB600 AC97 Audio */
#define USB_DEVICE_ATI_SB600_AZALIA	0x4383		/* SBx00 Azalia */
#define USB_DEVICE_ATI_SB600_PPB	0x4384		/* SBx00 USB to USB Bridge */
#define USB_DEVICE_ATI_SB600_SMB	0x4385		/* SBx00 SMBus Controller */
#define USB_DEVICE_ATI_SB600_USB_EHCI	0x4386		/* SB600 USB EHCI Controller */
#define USB_DEVICE_ATI_SB600_USB_OHCI0	0x4387		/* SB600 USB OHCI0 Controller */
#define USB_DEVICE_ATI_SB600_USB_OHCI1	0x4388		/* SB600 USB OHCI1 Controller */
#define USB_DEVICE_ATI_SB600_USB_OHCI2	0x4389		/* SB600 USB OHCI2 Controller */
#define USB_DEVICE_ATI_SB600_USB_OHCI3	0x438a		/* SB600 USB OHCI3 Controller */
#define USB_DEVICE_ATI_SB600_USB_OHCI4	0x438b		/* SB600 USB OHCI4 Controller */
#define USB_DEVICE_ATI_SB600_AC97_MODEM	0x438e		/* SB600 AC97 Modem */
#define USB_DEVICE_ATI_IXP_IDE_600	0x438c		/* SB600 IXP IDE Controller */
#define USB_DEVICE_ATI_SB600_PLB_438D	0x438d		/* SB600 USB to LPC Bridge */
#define USB_DEVICE_ATI_SB700_SATA_IDE	0x4390		/* SB700-SB900 SATA Controller (IDE mode) */
#define USB_DEVICE_ATI_SB700_SATA_AHCI	0x4391		/* SB700-SB900 SATA Controller (AHCI mode) */
#define USB_DEVICE_ATI_SB700_SATA_RAID	0x4392		/* SB700-SB900 RAID SATA Controller */
#define USB_DEVICE_ATI_SB700_SATA_RAID5	0x4393		/* SB700-SB900 RAID5 SATA Controller */
#define USB_DEVICE_ATI_SB700_SATA_FC	0x4394		/* SB700-SB900 FC SATA Controller */
#define USB_DEVICE_ATI_SB700_SATA_AHCI2	0x4395		/* SB700-SB900 SATA Controller (AHCI mode) */
#define USB_DEVICE_ATI_SB700_USB_EHCI	0x4396		/* SB700-SB900 USB EHCI Controller */
#define USB_DEVICE_ATI_SB800_SATA	0x4395		/* SB800/SB900 SATA Controller */
#define USB_DEVICE_ATI_SB700_USB_OHCI0	0x4397		/* SB700-SB900 USB OHCI Controller */
#define USB_DEVICE_ATI_SB700_USB_OHCI1	0x4398		/* SB700-SB900 USB OHCI Controller */
#define USB_DEVICE_ATI_SB700_USB_OHCI2	0x4399		/* SB700-SB900 USB OHCI Controller */
#define USB_DEVICE_ATI_SB700_IDE	0x439c		/* SB700-SB900 IDE Controller */
#define USB_DEVICE_ATI_SB700_LPC	0x439d		/* SB700-SB900 LPC Host Controller */
#define USB_DEVICE_ATI_SB700_USBE0	0x43a0		/* SB700-SB900 USB to USB bridge (USBe 0) */
#define USB_DEVICE_ATI_SB700_USBE1	0x43a1		/* SB700-SB900 USB to USB bridge (USBe 1) */
#define USB_DEVICE_ATI_SB900_USBE2	0x43a2		/* SB900 USB to USB bridge (USBe 2) */
#define USB_DEVICE_ATI_SB900_USBE3	0x43a3		/* SB900 USB to USB bridge (USBe 3) */
#define USB_DEVICE_ATI_MACH64_CT	0x4354		/* Mach64 CT */
#define USB_DEVICE_ATI_MACH64_CX	0x4358		/* Mach64 CX */
#define USB_DEVICE_ATI_RADEON_RS250_D7	0x4437		/* Radeon Mobility 7000 IGP */
#define USB_DEVICE_ATI_RAGE_PRO_AGP	0x4742		/* 3D Rage Pro (AGP) */
#define USB_DEVICE_ATI_RAGE_PRO_AGP1X	0x4744		/* 3D Rage Pro (AGP 1x) */
#define USB_DEVICE_ATI_RAGE_PRO_USB_B	0x4749		/* 3D Rage Pro Turbo */
#define USB_DEVICE_ATI_RAGE_XC_USB66	0x474c		/* Rage XC (USB66) */
#define USB_DEVICE_ATI_RAGE_XL_AGP	0x474d		/* Rage XL (AGP) */
#define USB_DEVICE_ATI_RAGE_XC_AGP	0x474e		/* Rage XC (AGP) */
#define USB_DEVICE_ATI_RAGE_XL_USB66	0x474f		/* Rage XL (USB66) */
#define USB_DEVICE_ATI_RAGE_PRO_USB_P	0x4750		/* 3D Rage Pro */
#define USB_DEVICE_ATI_RAGE_PRO_USB_L	0x4751		/* 3D Rage Pro (limited 3D) */
#define USB_DEVICE_ATI_RAGE_XL_USB	0x4752		/* Rage XL */
#define USB_DEVICE_ATI_RAGE_XC_USB	0x4753		/* Rage XC */
#define USB_DEVICE_ATI_RAGE_II	0x4754		/* 3D Rage I/II */
#define USB_DEVICE_ATI_RAGE_IIP	0x4755		/* 3D Rage II+ */
#define USB_DEVICE_ATI_RAGE_IIC_USB	0x4756		/* 3D Rage IIC */
#define USB_DEVICE_ATI_RAGE_IIC_AGP_B	0x4757		/* 3D Rage IIC (AGP) */
#define USB_DEVICE_ATI_MACH64_GX	0x4758		/* Mach64 GX */
#define USB_DEVICE_ATI_RAGE_IIC	0x4759		/* 3D Rage IIC */
#define USB_DEVICE_ATI_RAGE_IIC_AGP_P	0x475a		/* 3D Rage IIC (AGP) */
#define USB_DEVICE_ATI_RADEON_RV250_4966	0x4966		/* Radeon 9000/PRO If */
#define USB_DEVICE_ATI_RADEON_RV250_4967	0x4967		/* Radeon 9000 Ig */
#define USB_DEVICE_ATI_RADEON_R420_JH	0x4a48		/* Radeon X800 (R420) JH */
#define USB_DEVICE_ATI_RADEON_R420_JI	0x4a49		/* Radeon X800PRO (R420) JI */
/* XXX 4a4a is generic, the SE should be 4a4f */
#define USB_DEVICE_ATI_RADEON_R420_JJ	0x4a4a		/* Radeon X800SE (R420) JJ */
/* XXX 4a4b should be the XT */
#define USB_DEVICE_ATI_RADEON_R420_JK	0x4a4b		/* Radeon X800 (R420) JK */
#define USB_DEVICE_ATI_RADEON_R420_JL	0x4a4c		/* Radeon X800 (R420) JL */
#define USB_DEVICE_ATI_RADEON_R420_JM	0x4a4d		/* FireGL X3 (R420) JM */
#define USB_DEVICE_ATI_RADEON_R420_JN	0x4a4e		/* Radeon Mobility 9800 (M18) JN */
/* Duplicate, maybe this entry should be 4a50, XT Platinum */
#define USB_DEVICE_ATI_RADEON_R420_JP	0x4a4e		/* Radeon X800XT (R420) JP */
#define USB_DEVICE_ATI_RAGE_LT_PRO_AGP	0x4c42		/* 3D Rage LT Pro (AGP 133MHz) */
#define USB_DEVICE_ATI_RAGE_LT_PRO_AGP66	0x4c44		/* 3D Rage LT Pro (AGP 66MHz) */
#define USB_DEVICE_ATI_RAGE_MOB_M3_USB	0x4c45		/* Rage Mobility M3 */
#define USB_DEVICE_ATI_RAGE_MOB_M3_AGP	0x4c46		/* Rage Mobility M3 (AGP) */
#define USB_DEVICE_ATI_RAGE_LT	0x4c47		/* 3D Rage LT */
#define USB_DEVICE_ATI_RAGE_LT_PRO_USB	0x4c49		/* 3D Rage LT Pro */
#define USB_DEVICE_ATI_RAGE_MOBILITY	0x4c4d		/* Rage Mobility */
#define USB_DEVICE_ATI_RAGE_L_MOBILITY	0x4c4e		/* Rage L Mobility */
#define USB_DEVICE_ATI_RAGE_LT_PRO	0x4c50		/* 3D Rage LT Pro */
#define USB_DEVICE_ATI_RAGE_LT_PRO2	0x4c51		/* 3D Rage LT Pro */
#define USB_DEVICE_ATI_RAGE_MOB_M1_USB	0x4c52		/* Rage Mobility M1 (USB) */
#define USB_DEVICE_ATI_RAGE_L_MOB_M1_USB	0x4c53		/* Rage L Mobility (USB) */
#define USB_DEVICE_ATI_RADEON_RV200_LW	0x4c57		/* Radeon Mobility M7 LW */
#define USB_DEVICE_ATI_RADEON_RV200_LX	0x4c58		/* FireGL Mobility 7800 M7 LX */
#define USB_DEVICE_ATI_RADEON_RV100_LY	0x4c59		/* Radeon Mobility M6 LY */
#define USB_DEVICE_ATI_RADEON_RV100_LZ	0x4c5a		/* Radeon Mobility M6 LZ */
#define USB_DEVICE_ATI_RADEON_RV250_4C64	0x4c64		/* FireGL Mobility 9000 (M9) Ld */
#define USB_DEVICE_ATI_RADEON_RV250_4C66	0x4c66		/* Radeon Mobility 9000 (M9) Lf */
#define USB_DEVICE_ATI_RADEON_RV250_4C67	0x4c67		/* Radeon Mobility 9000 (M9) Lg */
#define USB_DEVICE_ATI_RADEON_128_AGP4X	0x4d46		/* Radeon Mobility 128 AGP 4x */
#define USB_DEVICE_ATI_RADEON_128_AGP2X	0x4d4c		/* Radeon Mobility 128 AGP 2x */
#define USB_DEVICE_ATI_RADEON_R300_ND	0x4e44		/* Radeon 9700 ND */
#define USB_DEVICE_ATI_RADEON_R300_NE	0x4e45		/* Radeon 9700/9500Pro NE */
#define USB_DEVICE_ATI_RADEON_R300_NF	0x4e46		/* Radeon 9700 NF */
#define USB_DEVICE_ATI_RADEON_R300_NG	0x4e47		/* FireGL X1 NG */
#define USB_DEVICE_ATI_RADEON_R350_NH	0x4e48		/* Radeon 9800PRO NH */
#define USB_DEVICE_ATI_RADEON_R350_NI	0x4e49		/* Radeon 9800 NI */
#define USB_DEVICE_ATI_RADEON_R360_NJ	0x4e4a		/* Radeon 9800XT NJ */
#define USB_DEVICE_ATI_RADEON_R350_NK	0x4e4b		/* FireGL X2 NK */
#define USB_DEVICE_ATI_RADEON_RV350_NP	0x4e50		/* Radeon Mobility 9600/9700 (M10/11) NP */
#define USB_DEVICE_ATI_RADEON_RV350_NQ	0x4e41		/* Radeon Mobility 9600 (M10) NQ */
#define USB_DEVICE_ATI_RADEON_RV350_NR	0x4e52		/* Radeon Mobility 9600 (M11) NR */
#define USB_DEVICE_ATI_RADEON_RV350_NS	0x4e53		/* Radeon Mobility 9600 (M10) NS */
#define USB_DEVICE_ATI_RADEON_RV350_NT	0x4e54		/* FireGL Mobility T2 (M10) NT */
#define USB_DEVICE_ATI_RADEON_RV350_NV	0x4e56		/* FireGL Mobility T2e (M11) NV */
#define USB_DEVICE_ATI_RADEON_9700_9500_S	0x4e64		/* Radeon 9700/9500 Series Secondary */
#define USB_DEVICE_ATI_RADEON_9700_9500_S2	0x4e65		/* Radeon 9700/9500 Series Secondary */
#define USB_DEVICE_ATI_RADEON_9600_2	0x4e66		/* Radeon 9600TX Secondary */
#define USB_DEVICE_ATI_RADEON_9800_PRO_2	0x4e68		/* Radeon 9800 Pro Secondary */
#define USB_DEVICE_ATI_RAGE1USB	0x5041		/* Rage 128 Pro USB */
#define USB_DEVICE_ATI_RAGE1AGP2X	0x5042		/* Rage 128 Pro AGP 2x */
#define USB_DEVICE_ATI_RAGE1AGP4X	0x5043		/* Rage 128 Pro AGP 4x */
#define USB_DEVICE_ATI_RAGE1USBT	0x5044		/* Rage 128 Pro USB (TMDS) */
#define USB_DEVICE_ATI_RAGE1AGP2XT	0x5045		/* Rage 128 Pro AGP 2x (TMDS) */
#define USB_DEVICE_ATI_RAGE1AGP4XT	0x5046		/* Rage Fury MAXX AGP 4x (TMDS) */
#define USB_DEVICE_ATI_RAGE2USB	0x5047		/* Rage 128 Pro USB */
#define USB_DEVICE_ATI_RAGE2AGP2X	0x5048		/* Rage 128 Pro AGP 2x */
#define USB_DEVICE_ATI_RAGE2AGP4X	0x5049		/* Rage 128 Pro AGP 4x */
#define USB_DEVICE_ATI_RAGE2USBT	0x504a		/* Rage 128 Pro USB (TMDS) */
#define USB_DEVICE_ATI_RAGE2AGP2XT	0x504b		/* Rage 128 Pro AGP 2x (TMDS) */
#define USB_DEVICE_ATI_RAGE2AGP4XT	0x504c		/* Rage 128 Pro AGP 4x (TMDS) */
#define USB_DEVICE_ATI_RAGE3USB	0x504d		/* Rage 128 Pro USB */
#define USB_DEVICE_ATI_RAGE3AGP2X	0x504e		/* Rage 128 Pro AGP 2x */
#define USB_DEVICE_ATI_RAGE3AGP4X	0x504f		/* Rage 128 Pro AGP 4x */
#define USB_DEVICE_ATI_RAGE3USBT	0x5050		/* Rage 128 Pro USB (TMDS) */
#define USB_DEVICE_ATI_RAGE3AGP2XT	0x5051		/* Rage 128 Pro AGP 2x (TMDS) */
#define USB_DEVICE_ATI_RAGE3AGP4XT	0x5052		/* Rage 128 Pro AGP 4x (TMDS) */
#define USB_DEVICE_ATI_RAGE4USB	0x5053		/* Rage 128 Pro USB */
#define USB_DEVICE_ATI_RAGE4AGP2X	0x5054		/* Rage 128 Pro AGP 2x */
#define USB_DEVICE_ATI_RAGE4AGP4X	0x5055		/* Rage 128 Pro AGP 4x */
#define USB_DEVICE_ATI_RAGE4USBT	0x5056		/* Rage 128 Pro USB (TMDS) */
#define USB_DEVICE_ATI_RAGE4AGP2XT	0x5057		/* Rage 128 Pro AGP 2x (TMDS) */
#define USB_DEVICE_ATI_RAGE4AGP4XT	0x5058		/* Rage 128 Pro AGP 4x (TMDS) */
#define USB_DEVICE_ATI_RADEON_R100_QD	0x5144		/* Radeon QD */
#define USB_DEVICE_ATI_RADEON_R100_QE	0x5145		/* Radeon QE */
#define USB_DEVICE_ATI_RADEON_R100_QF	0x5146		/* Radeon QF */
#define USB_DEVICE_ATI_RADEON_R100_QG	0x5147		/* Radeon QG */
#define USB_DEVICE_ATI_RADEON_R200_QH	0x5148		/* FireGL 8700/8800 QH */
#define USB_DEVICE_ATI_RADEON_R200_QL	0x514c		/* Radeon 8500 QL */
#define USB_DEVICE_ATI_RADEON_R200_QM	0x514d		/* Radeon 9100 QM */
#define USB_DEVICE_ATI_RADEON_RV200_QW	0x5157		/* Radeon 7500 QW */
#define USB_DEVICE_ATI_RADEON_RV200_QX	0x5158		/* Radeon 7500 QX */
#define USB_DEVICE_ATI_RADEON_RV100_QY	0x5159		/* Radeon 7000/VE QY */
#define USB_DEVICE_ATI_RADEON_RV100_QZ	0x515a		/* Radeon 7000/VE QZ */
#define USB_DEVICE_ATI_ES1000	0x515e		/* ES1000 */
#define USB_DEVICE_ATI_RADEON_9100_S	0x516d		/* Radeon 9100 Series Secondary */
#define USB_DEVICE_ATI_RAGEGLUSB	0x5245		/* Rage 128 GL USB */
#define USB_DEVICE_ATI_RAGEGLAGP	0x5246		/* Rage 128 GL AGP 2x */
#define USB_DEVICE_ATI_RAGEVRUSB	0x524b		/* Rage 128 VR USB */
#define USB_DEVICE_ATI_RAGEVRAGP	0x524c		/* Rage 128 VR AGP 2x */
#define USB_DEVICE_ATI_RAGE4XUSB	0x5345		/* Rage 128 4x USB */
#define USB_DEVICE_ATI_RAGE4XA2X	0x5346		/* Rage 128 4x AGP 2x */
#define USB_DEVICE_ATI_RAGE4XA4X	0x5347		/* Rage 128 4x AGP 4x */
#define USB_DEVICE_ATI_RAGE4X	0x5348		/* Rage 128 4x */
#define USB_DEVICE_ATI_RAGE24XUSB	0x534b		/* Rage 128 4x USB */
#define USB_DEVICE_ATI_RAGE24XA2X	0x534c		/* Rage 128 4x AGP 2x */
#define USB_DEVICE_ATI_RAGE24XA4X	0x534d		/* Rage 128 4x AGP 4x */
#define USB_DEVICE_ATI_RAGE24X	0x534e		/* Rage 128 4x */
#define USB_DEVICE_ATI_RAGE128PROULTRATF	0x5446		/* Rage 128 Pro Ultra TF AGP */
#define USB_DEVICE_ATI_RADEON_RV370_5460	0x5460		/* Radeon Mobility M300 (M22) 5460 */
#define USB_DEVICE_ATI_RADEON_RV370_5464	0x5464		/* FireGL M22 GL 5464 */
#define USB_DEVICE_ATI_RADEON_R423_UH	0x5548		/* Radeon X800 (R423) UH */
#define USB_DEVICE_ATI_RADEON_R423_UI	0x5549		/* Radeon X800PRO (R423) UI */
#define USB_DEVICE_ATI_RADEON_R423_UJ	0x554a		/* Radeon X800LE (R423) UJ */
#define USB_DEVICE_ATI_RADEON_R423_UK	0x554b		/* Radeon X800SE (R423) UK */
#define USB_DEVICE_ATI_RADEON_R430_554F	0x554f		/* Radeon X800 GTO (R430) 554F */
#define USB_DEVICE_ATI_RADEON_R423_UQ	0x5551		/* FireGL V7200 (R423) UQ */
#define USB_DEVICE_ATI_RADEON_R423_UR	0x5552		/* FireGL V5100 (R423) UR */
#define USB_DEVICE_ATI_RADEON_R423_UT	0x5554		/* FireGL V7100 (R423) UT */
#define USB_DEVICE_ATI_RADEON_R430_556F	0x556f		/* Radeon X800 GTO (R430) Secondary */
#define USB_DEVICE_ATI_MACH64_VT	0x5654		/* Mach64 VT */
#define USB_DEVICE_ATI_MACH64_VTB	0x5655		/* Mach64 VTB */
#define USB_DEVICE_ATI_MACH64_VT4	0x5656		/* Mach64 VT4 */
#define USB_DEVICE_ATI_RS300_HB	0x5833		/* RS300 Host Bridge */
#define USB_DEVICE_ATI_RADEON_RS300_X4	0x5834		/* Radeon 9100 IGP (A4) */
#define USB_DEVICE_ATI_RADEON_RS300_X5	0x5835		/* Radeon Mobility 9100 IGP (U3) */
#define USB_DEVICE_ATI_RS300_AGP	0x5838		/* RS300 AGP Interface */
#define USB_DEVICE_ATI_RADEON_9200_PRO_S	0x5940		/* Radeon 9200 Pro Secondary */
#define USB_DEVICE_ATI_RADEON_9200_S	0x5941		/* Radeon 9200 Secondary */
#define USB_DEVICE_ATI_RS480_HB	0x5950		/* RS480 Host Bridge */
#define USB_DEVICE_ATI_RD580	0x5952		/* RD580 CrossFire Xpress 3200 Host Bridge */
#define USB_DEVICE_ATI_RADEON_RV370_5954	0x5954		/* Radeon Xpress 200G Series */
#define USB_DEVICE_ATI_RD790_NB	0x5956		/* RD790 North Bridge (Dual Slot) */
#define USB_DEVICE_ATI_RX780_790_HB	0x5957		/* RX780/RX790 Chipset Host Bridge */
#define USB_DEVICE_ATI_RADEON_RV280_5960	0x5960		/* Radeon 9200PRO 5960 */
#define USB_DEVICE_ATI_RADEON_RV280_5961	0x5961		/* Radeon 9200 5961 */
#define USB_DEVICE_ATI_RADEON_RV280_5962	0x5962		/* Radeon 9200 5962 */
#define USB_DEVICE_ATI_RADEON_RV280_5963	0x5963		/* Radeon 9200 5963 */
#define USB_DEVICE_ATI_RADEON_RV280_5964	0x5964		/* Radeon 9200SE 5964 */
#define USB_DEVICE_ATI_RS482M	0x5975		/* Radeon Xpress Series (RS482M) */
#define USB_DEVICE_ATI_RD790_PPB_GFX0_A	0x5978		/* RD790 USB Bridge GFX0 Port A */
#define USB_DEVICE_ATI_RD790_PPB_GFX0_B	0x5979		/* RD790 USB Bridge GFX0 Port B */
#define USB_DEVICE_ATI_RD790_PPB_GPP_A	0x597a		/* RD790 USB Express Bridge GPP Port A */
#define USB_DEVICE_ATI_RD790_PPB_GPP_B	0x597b		/* RD790 USB Express Bridge GPP Port B */
#define USB_DEVICE_ATI_RD790_PPB_GPP_C	0x597c		/* RD790 USB Express Bridge GPP Port C */
#define USB_DEVICE_ATI_RD790_PPB_GPP_D	0x597d		/* RD790 USB Express Bridge GPP Port D */
#define USB_DEVICE_ATI_RD790_PPB_GPP_E	0x597e		/* RD790 USB Express Bridge GPP Port E */
#define USB_DEVICE_ATI_RD790_PPB_GPP_F	0x597f		/* RD790 USB Express Bridge GPP Port F */
#define USB_DEVICE_ATI_RD790_PPB_GFX1_A	0x5980		/* RD790 USB Bridge GFX1 Port A */
#define USB_DEVICE_ATI_RD790_PPB_GFX1_B	0x5981		/* RD790 USB Bridge GFX1 Port B */
#define USB_DEVICE_ATI_RD790_PPB_NBSB	0x5982		/* RD790 USB Bridge (NB-SB Link) */
#define USB_DEVICE_ATI_RD890_NB_DS16	0x5a10		/* RD890 North Bridge Dual Slot 2x16 GFX */
#define USB_DEVICE_ATI_RD890_NB_SS	0x5a11		/* RD890 North Bridge Single Slot GFX */
#define USB_DEVICE_ATI_RD890_NB_DS8	0x5a12		/* RD890 North Bridge Dual Slot 2x8 GFX */
#define USB_DEVICE_ATI_RD890_PPB_GFX0_A	0x5a13		/* RD890 USB Bridge GFX0 Port A */
#define USB_DEVICE_ATI_RD890_PPB_GFX0_B	0x5a14		/* RD890 USB Bridge GFX0 Port B */
#define USB_DEVICE_ATI_RD890_PPB_GPP_A	0x5a15		/* RD890 USB Express Bridge GPP Port A */
#define USB_DEVICE_ATI_RD890_PPB_GPP_B	0x5a16		/* RD890 USB Express Bridge GPP Port B */
#define USB_DEVICE_ATI_RD890_PPB_GPP_C	0x5a17		/* RD890 USB Express Bridge GPP Port C */
#define USB_DEVICE_ATI_RD890_PPB_GPP_D	0x5a18		/* RD890 USB Express Bridge GPP Port D */
#define USB_DEVICE_ATI_RD890_PPB_GPP_E	0x5a19		/* RD890 USB Express Bridge GPP Port E */
#define USB_DEVICE_ATI_RD890_PPB_GPP_F	0x5a1a		/* RD890 USB Express Bridge GPP Port F */
#define USB_DEVICE_ATI_RD890_PPB_GPP_G	0x5a1b		/* RD890 USB Express Bridge GPP Port G */
#define USB_DEVICE_ATI_RD890_PPB_GPP_H	0x5a1c		/* RD890 USB Express Bridge GPP Port H */
#define USB_DEVICE_ATI_RD890_PPB_GFX1_A	0x5a1d		/* RD890 USB Bridge GFX1 Port A */
#define USB_DEVICE_ATI_RD890_PPB_GFX1_B	0x5a1e		/* RD890 USB Bridge GFX1 Port B */
#define USB_DEVICE_ATI_RD890_PPB_NBSB	0x5a1f		/* RD890 USB Bridge (NB-SB Link) */
#define USB_DEVICE_ATI_RD890_IOMMU	0x5a23		/* RD890 IOMMU */
#define USB_DEVICE_ATI_RADEON_XPRESS_200	0x5a33		/* Radeon Xpress 200 */
#define USB_DEVICE_ATI_RS480_XRP	0x5a34		/* RS480 USB Express Root Port */
#define USB_DEVICE_ATI_RS480_PPB_5A36	0x5a36		/* RS480 USB Express Bridge */
#define USB_DEVICE_ATI_RS480_PPB_5A37	0x5a37		/* RS480 USB Express Bridge */
#define USB_DEVICE_ATI_RS480_PPB_5A38	0x5a38		/* RS480 USB Express Bridge */
#define USB_DEVICE_ATI_RS480_PPB_5A3F	0x5a3f		/* RS480 USB Express Bridge */
#define USB_DEVICE_ATI_RADEON_RV370_5B60	0x5b60		/* Radeon X300 (RV370) 5B60 */
#define USB_DEVICE_ATI_RADEON_RV380_5B62	0x5b62		/* Radeon X600 USB Express */
#define USB_DEVICE_ATI_RADEON_RV370_5B63	0x5b63		/* Radeon Sapphire X550 Silent */
#define USB_DEVICE_ATI_RADEON_RV370_5B64	0x5b64		/* FireGL V3100 (RV370) 5B64 */
#define USB_DEVICE_ATI_RADEON_RV370_5B65	0x5b65		/* FireGL D1100 (RV370) 5B65 */
#define USB_DEVICE_ATI_RADEON_X300_S	0x5b70		/* Radeon X300 Series Secondary */
#define USB_DEVICE_ATI_RADEON_RV370_5B73	0x5b73		/* Radeon RV370 Secondary */
#define USB_DEVICE_ATI_RADEON_RV280_5C61	0x5c61		/* Radeon Mobility 9200 (M9+) */
#define USB_DEVICE_ATI_RADEON_RV280_5C63	0x5c63		/* Radeon Mobility 9200 (M9+) */
#define USB_DEVICE_ATI_RADEON_9200SE_S	0x5d44		/* Radeon 9200SE Secondary */
#define USB_DEVICE_ATI_RADEON_X850XT	0x5d52		/* Radeon X850 XT */
#define USB_DEVICE_ATI_RADEON_R423_5D57	0x5d57		/* Radeon X800XT (R423) 5D57 */
#define USB_DEVICE_ATI_RADEON_X850XT_S	0x5d72		/* Radeon X850 XT Secondary */
#define USB_DEVICE_ATI_RADEON_X700	0x5e4b		/* Radeon X700 Pro */
#define USB_DEVICE_ATI_RADEON_X700_S	0x5e6b		/* Radeon X700 Pro Secondary */
#define USB_DEVICE_ATI_RADEON_HD5870	0x6898		/* Radeon HD 5870 Cypress */
#define USB_DEVICE_ATI_RADEON_HD5600_RD	0x68c1		/* Radeon HD 5600 Redwood */
#define USB_DEVICE_ATI_RADEON_HD5450	0x68f9		/* Radeon HD 5450 */
#define USB_DEVICE_ATI_RADEON_X1300	0x7146		/* Radeon X1300 Series (RV515) */
#define USB_DEVICE_ATI_RADEON_X1300_S	0x7166		/* Radeon X1300 Series (RV515) Secondary */
#define USB_DEVICE_ATI_RADEON_X1600XT	0x71c0		/* Radeon X1600 XT */
#define USB_DEVICE_ATI_RADEON_X1600	0x71c5		/* Radeon Mobility X1600 */
#define USB_DEVICE_ATI_RADEON_X1600XT_S	0x71e0		/* Radeon X1600 XT Secondary */
#define USB_DEVICE_ATI_RADEON_X1950	0x7280		/* Radeon X1950 PRO */
#define USB_DEVICE_ATI_RADEON_X1950_S	0x72a0		/* Radeon X1950 PRO Secondary */
#define USB_DEVICE_ATI_RADEON_RS300_7834	0x7834		/* Radeon 9100 PRO IGP */
#define USB_DEVICE_ATI_RADEON_RS300_7835	0x7835		/* Radeon 9200 IGP */
#define USB_DEVICE_ATI_RS690_HB_7910	0x7910		/* RS690 Host Bridge */
#define USB_DEVICE_ATI_RS690_HB_7911	0x7911		/* RS740 Host Bridge */
#define USB_DEVICE_ATI_RS690_PPB_7912	0x7912		/* RS690 GFX Bridge */
#define USB_DEVICE_ATI_RS690_PPB_7913	0x7913		/* RS690 USB Express Bridge GFX */
#define USB_DEVICE_ATI_RS690_PPB_7914	0x7914		/* RS690 USB Express Bridge GPP Port A */
#define USB_DEVICE_ATI_RS690_PPB_7915	0x7915		/* RS690 USB Express Bridge GPP Port B */
#define USB_DEVICE_ATI_RS690_PPB_7916	0x7916		/* RS690 USB Express Bridge GPP Port C */
#define USB_DEVICE_ATI_RS690_PPB_7917	0x7917		/* RS690 USB Express Bridge GPP Port D */
#define USB_DEVICE_ATI_RADEON_HD4850	0x9442		/* Radeon HD4850 */
#define USB_DEVICE_ATI_RADEON_HD4650	0x9498		/* Radeon HD4650 */
#define USB_DEVICE_ATI_RADEON_HD2400_XT	0x94c1		/* Radeon HD2400 XT */
#define USB_DEVICE_ATI_RADEON_HD2400_PRO	0x94c3		/* Radeon HD2400 Pro */
#define USB_DEVICE_ATI_RADEON_HD2400_M72	0x94c9		/* Mobility Radeon HD 2400 */
#define USB_DEVICE_ATI_RADEON_HD3870	0x9501		/* Radeon HD3870 */
#define USB_DEVICE_ATI_RADEON_HD4350	0x954f		/* Radeon HD4350 */
#define USB_DEVICE_ATI_RADEON_HD4500_M93	0x9555		/* Mobility Radeon HD 4500 */
#define USB_DEVICE_ATI_RADEON_HD2600_M76	0x9581		/* Mobility Radeon HD 2600 */
#define USB_DEVICE_ATI_RADEON_HD2600PROAGP	0x9587		/* Radeon HD2600 Pro AGP */
#define USB_DEVICE_ATI_RADEON_HD2600_XT	0x9588		/* Radeon HD2600 XT GDDR3 */
#define USB_DEVICE_ATI_RADEON_HD2600_PRO	0x9589		/* Radeon HD 2600 Pro */
#define USB_DEVICE_ATI_RADEON_HD3650_M	0x9591		/* Mobility Radeon HD 3650 */
#define USB_DEVICE_ATI_RADEON_HD3650_AGP	0x9596		/* Radeon HD3650 AGP */
#define USB_DEVICE_ATI_RADEON_HD3650	0x9598		/* Radeon HD3650 */
#define USB_DEVICE_ATI_RADEON_HD3400_M82	0x95c4		/* Mobility Radeon HD 3400 Series (M82) */
#define USB_DEVICE_ATI_RADEON_HD4250_S	0x95c5		/* Radeon HD4250 GPU (RV610) Secondary */
#define USB_DEVICE_ATI_RADEON_HD6520G	0x9647		/* Radeon HD6520G */
#define USB_DEVICE_ATI_RADEON_HD4200	0x9712		/* Radeon HD4200 Mobility */
#define USB_DEVICE_ATI_RADEON_HD4250	0x9715		/* Radeon HD4250 GPU (RS880) */
#define USB_DEVICE_ATI_RADEON_HD6310	0x9802		/* Radeon HD6310 Graphics */
#define USB_DEVICE_ATI_RADEON_HD6320	0x9806		/* Radeon HD6320 Graphics */
#define USB_DEVICE_ATI_RADEON_HD7340	0x9808		/* Radeon HD7340 Graphics */
#define USB_DEVICE_ATI_RADEON_HD2600_HD	0xaa08		/* Radeon HD2600 HD Audio Controller */
#define USB_DEVICE_ATI_RADEON_HD4350_HD	0xaa38		/* Radeon HD4350 HD Audio Controller */
#define USB_DEVICE_ATI_RADEON_HD5600_HDMI	0xaa60		/* Redwood HDMI Audio */

/* Auravision products */
#define USB_DEVICE_AURAVISION_VXP524	0x01f7		/* VxP524 USB Video Processor */

/* Aureal Semiconductor */
#define USB_DEVICE_AUREAL_AU8820	0x0001		/* AU8820 Vortex Digital Audio Processor */
#define USB_DEVICE_AUREAL_AU8830	0x0002		/* AU8830 Vortex 3D Digital Audio Processor */

/* Applied Micro Circuts products */
#define USB_DEVICE_AMCIRCUITS_S5933	0x4750		/* S5933 USB Matchmaker */
#define USB_DEVICE_AMCIRCUITS_LANAI	0x8043		/* Myrinet LANai Interface */
#define USB_DEVICE_AMCIRCUITS_CAMAC	0x812d		/* FZJ/ZEL CAMAC Controller */
#define USB_DEVICE_AMCIRCUITS_VICBUS	0x812e		/* FZJ/ZEL VICBUS Interface */
#define USB_DEVICE_AMCIRCUITS_USBSYNC	0x812f		/* FZJ/ZEL Synchronisation Module */
#define USB_DEVICE_AMCIRCUITS_ADDI7800	0x818e		/* ADDI-DATA AUSB-7800 8-port Serial */
#define USB_DEVICE_AMCIRCUITS_S5920	0x5920		/* S5920 USB Target */

/* ASPEED Technology products */
#define USB_DEVICE_ASPEED_AST1150	0x1150		/* AST1150 USBe-to-USB bridge */
#define USB_DEVICE_ASPEED_AST1180	0x1180		/* AST1180 */
#define USB_DEVICE_ASPEED_AST2000	0x2000		/* ASPEED Graphics Family */

/* Atheros Communications products */
#define USB_DEVICE_ATHEROS_AR5201	0x0007		/* AR5201 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR5311	0x0011		/* AR5211 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR5211	0x0012		/* AR5211 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR5212	0x0013		/* AR5212 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR5212_2	0x0014		/* AR5212 */
#define USB_DEVICE_ATHEROS_AR5212_3	0x0015		/* AR5212 */
#define USB_DEVICE_ATHEROS_AR5212_4	0x0016		/* AR5212 */
#define USB_DEVICE_ATHEROS_AR5212_5	0x0017		/* AR5212 */
#define USB_DEVICE_ATHEROS_AR5212_6	0x0018		/* AR5212 */
#define USB_DEVICE_ATHEROS_AR5212_7	0x0019		/* AR5212 */
#define USB_DEVICE_ATHEROS_AR2413	0x001a		/* AR2413 */
#define USB_DEVICE_ATHEROS_AR5413	0x001b		/* AR5413 */
#define USB_DEVICE_ATHEROS_AR5424	0x001c		/* AR5424 */
#define USB_DEVICE_ATHEROS_AR5416	0x0023		/* AR5416 */
#define USB_DEVICE_ATHEROS_AR5418	0x0024		/* AR5418 */
#define USB_DEVICE_ATHEROS_AR9160	0x0027		/* AR9160 */
#define USB_DEVICE_ATHEROS_AR9280	0x0029		/* AR9280 */
#define USB_DEVICE_ATHEROS_AR9281	0x002a		/* AR9281 */
#define USB_DEVICE_ATHEROS_AR9285	0x002b		/* AR9285 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR2427	0x002c		/* AR2427 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR9227	0x002d		/* AR9227 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR9287	0x002e		/* AR9287 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR9300	0x0030		/* AR9300 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR9485	0x0032		/* AR9485 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR9462	0x0034		/* AR9462 Wireless LAN */
#define USB_DEVICE_ATHEROS_AR5201_AP	0x0207		/* AR5201 Wireless LAN Reference Card (Early AP11) */
#define USB_DEVICE_ATHEROS_AR5201_DEFAULT	0x1107		/* AR5201 Wireless LAN (no eeprom) */
#define USB_DEVICE_ATHEROS_AR5212_DEFAULT	0x1113		/* AR5212 Wireless LAN (no eeprom) */
#define USB_DEVICE_ATHEROS_AR5211_DEFAULT	0x1112		/* AR5211 Wireless LAN (no eeprom) */
#define USB_DEVICE_ATHEROS_AR5212_FPGA	0xf013		/* AR5212 Wireless LAN Reference Card (emulation board) */
#define USB_DEVICE_ATHEROS_AR5211_FPGA11B	0xf11b		/* AR5211 Wireless LAN Reference Card (11b emulation board) */
#define USB_DEVICE_ATHEROS_AR5211_LEGACY	0xff12		/* AR5211 Wireless LAN Reference Card (original emulation board) */

/* Atronics products */
#define USB_DEVICE_ATRONICS_IDE_2015PL	0x2015		/* IDE-2023PL */

/* Avance Logic products */
#define USB_DEVICE_AVANCE_AVL2301	0x2301		/* AVL2301 */
#define USB_DEVICE_AVANCE_AVG2302	0x2302		/* AVG2302 */
#define USB_DEVICE_AVANCE2_ALG2301	0x2301		/* ALG2301 */
#define USB_DEVICE_AVANCE2_ALG2302	0x2302		/* ALG2302 */
#define USB_DEVICE_AVANCE2_ALS4000	0x4000		/* ALS4000 Audio */

/* Avlab Technology products */
#define USB_DEVICE_AVLAB_USB2S	0x2130		/* Low Profile USB 4 Serial */
#define USB_DEVICE_AVLAB_LPUSB4S	0x2150		/* Low Profile USB 4 Serial */
#define USB_DEVICE_AVLAB_LPUSB4S_2	0x2152		/* Low Profile USB 4 Serial */

/* CCUBE products */
#define USB_DEVICE_CCUBE_CINEMASTER	0x8888		/* Cinemaster C 3.0 DVD Decoder */

/* AVM products */
#define USB_DEVICE_AVM_FRITZ_CARD	0x0a00		/* Fritz! Card ISDN Interface */
#define USB_DEVICE_AVM_FRITZ_USB_V2_ISDN	0x0e00		/* Fritz!USB v2.0 ISDN Interface */
#define USB_DEVICE_AVM_B1	0x0700		/* Basic Rate B1 ISDN Interface */
#define USB_DEVICE_AVM_T1	0x1200		/* Primary Rate T1 ISDN Interface */

/* RMI products */
#define USB_DEVICE_RMI_XLR_USBX	0x000b		/* XLR USB-X bridge */
#define USB_DEVICE_RMI_XLS_USBE	0xabcd		/* XLS USBe-USBe bridge */

/* B & B Electronics Products */
#define USB_DEVICE_BBELEC_NON_ISOLATED_1_PORT	0x4201		/* single-channel RS-485 USB UART */
#define USB_DEVICE_BBELEC_NON_ISOLATED_2_PORT	0x4202		/* dual-channel RS-485 USB UART */
#define USB_DEVICE_BBELEC_NON_ISOLATED_4_PORT	0x4204		/* quad-channel RS-485 USB UART */
#define USB_DEVICE_BBELEC_NON_ISOLATED_8_PORT	0x4208		/* octal-channel RS-485 USB UART */
#define USB_DEVICE_BBELEC_ISOLATED_1_PORT	0x4211		/* single-channel Isolated RS-485 USB UART */
#define USB_DEVICE_BBELEC_ISOLATED_2_PORT	0x4212		/* dual-channel Isolated RS-485 USB UART */
#define USB_DEVICE_BBELEC_ISOLATED_4_PORT	0x4214		/* quad-channel Isolated RS-485 USB UART */
#define USB_DEVICE_BBELEC_ISOLATED_8_PORT	0x4218		/* octal-channel Isolated RS-485 USB UART */

/* Belkin products */
#define USB_DEVICE_BELKIN_F5D6001	0x6001		/* F5D6001 */
#define USB_DEVICE_BELKIN_F5D6020V3	0x6020		/* F5D6020v3 802.11b */
#define USB_DEVICE_BELKIN_F5D7010	0x701f		/* F5D7010 */

/* Stallion products */
#define USB_DEVICE_STALLION_EC8_32	0x0000		/* EC8/32 */
#define USB_DEVICE_STALLION_EC8_64	0x0002		/* EC8/64 */
#define USB_DEVICE_STALLION_EASYIO	0x0003		/* EasyIO */

/* Bit3 products */
#define USB_DEVICE_BIT3_USBVME617	0x0001		/* USB-VME Interface Mod. 617 */
#define USB_DEVICE_BIT3_USBVME618	0x0010		/* USB-VME Interface Mod. 618 */
#define USB_DEVICE_BIT3_USBVME2706	0x0300		/* USB-VME Interface Mod. 2706 */

/* Bluesteel Networks */
#define USB_DEVICE_BLUESTEEL_5501	0x0000		/* 5501 */
#define USB_DEVICE_BLUESTEEL_5601	0x5601		/* 5601 */

/* Broadcom products */
#define USB_DEVICE_BROADCOM_BCM5752	0x1600		/* BCM5752 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5752M	0x1601		/* BCM5752M NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5709	0x1639		/* BCM5709 NetXtreme II 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5709S	0x163a		/* BCM5709 NetXtreme II 1000baseSX Ethernet */
#define USB_DEVICE_BROADCOM_BCM5716	0x163b		/* BCM5716 NetXtreme II 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5716S	0x163c		/* BCM5716 NetXtreme II 1000baseSX Ethernet */
#define USB_DEVICE_BROADCOM_BCM5700	0x1644		/* BCM5700 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5701	0x1645		/* BCM5701 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5702	0x1646		/* BCM5702 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5703	0x1647		/* BCM5703 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5704C	0x1648		/* BCM5704C 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5704S_ALT	0x1649		/* BCM5704S 1000baseSX Ethernet */
#define USB_DEVICE_BROADCOM_BCM5706	0x164a		/* BCM5706 NetXtreme II 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5708	0x164c		/* BCM5708 NetXtreme II 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5702FE	0x164d		/* BCM5702FE 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM57710	0x164e		/* BCM57710 NetXtreme II 10Gb Ethernet */
#define USB_DEVICE_BROADCOM_BCM57711	0x164f		/* BCM57711 NetXtreme II 10Gb Ethernet */
#define USB_DEVICE_BROADCOM_BCM57711E	0x1650		/* BCM57711E NetXtreme II 10Gb Ethernet */
#define USB_DEVICE_BROADCOM_BCM5705	0x1653		/* BCM5705 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5705K	0x1654		/* BCM5705K 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5717	0x1655		/* BCM5717 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5718	0x1656		/* BCM5718 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5719	0x1657		/* BCM5719 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5721	0x1659		/* BCM5721 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5722	0x165a		/* BCM5722 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5723	0x165b		/* BCM5723 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5724	0x165c		/* BCM5724 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5705M	0x165d		/* BCM5705M 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5705M_ALT	0x165e		/* BCM5705M 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5720	0x165f		/* BCM5720 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM57712	0x1662		/* BCM57712 NetXtreme II 10Gb Ethernet */
#define USB_DEVICE_BROADCOM_BCM57712E	0x1663		/* BCM57712E NetXtreme II 10Gb Ethernet */
#define USB_DEVICE_BROADCOM_BCM5714	0x1668		/* BCM5714 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5714S	0x1669		/* BCM5714S 1000baseSX Ethernet */
#define USB_DEVICE_BROADCOM_BCM5780	0x166a		/* BCM5780 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5780S	0x166b		/* BCM5780S NetXtreme 1000baseSX Ethernet */
#define USB_DEVICE_BROADCOM_BCM5705F	0x166e		/* BCM5705F 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5754M	0x1672		/* BCM5754M NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5755M	0x1673		/* BCM5755M NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5756	0x1674		/* BCM5756 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5750	0x1676		/* BCM5750 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5751	0x1677		/* BCM5751 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5715	0x1678		/* BCM5715 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5715S	0x1679		/* BCM5715S 1000baseSX Ethernet */
#define USB_DEVICE_BROADCOM_BCM5754	0x167a		/* BCM5754 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5755	0x167b		/* BCM5755 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5750M	0x167c		/* BCM5750M 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5751M	0x167d		/* BCM5751M 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5751F	0x167e		/* BCM5751F 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5787F	0x167f		/* BCM5787F 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5761E	0x1680		/* BCM5761E 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5761	0x1681		/* BCM5761 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM57762	0x1682		/* BCM57762 Gigabit Ethernet */
#define USB_DEVICE_BROADCOM_BCM5764	0x1684		/* BCM5764 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM57766	0x1686		/* BCM57766 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5761S	0x1688		/* BCM5761S 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5761SE	0x1689		/* BCM5761SE 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM57760	0x1690		/* BCM57760 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM57788	0x1691		/* BCM57788 NetLink 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM57780	0x1692		/* BCM57780 NetXtreme 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5787M	0x1693		/* BCM5787M 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM57790	0x1694		/* BCM57790 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5782	0x1696		/* BCM5782 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5784M	0x1698		/* BCM5784M NetLink 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5785G	0x1699		/* BCM5785G 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5786	0x169a		/* BCM5786 NetLink 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5787	0x169b		/* BCM5787 NetLink 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5788	0x169c		/* BCM5788 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5789	0x169d		/* BCM5789 NetLink 1000baseT Ethernet */
#define USB_DEVICE_BROADCOM_BCM5785F	0x16a0		/* BCM5785F 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5702X	0x16a6		/* BCM5702X 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5703X	0x16a7		/* BCM5703X 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5704S	0x16a8		/* BCM5704S 1000baseSX Ethernet */
#define USB_DEVICE_BROADCOM_BCM5706S	0x16aa		/* BCM5706 NetXtreme II 1000baseSX */
#define USB_DEVICE_BROADCOM_BCM5708S	0x16ac		/* BCM5708 NetXtreme II 1000baseSX */
#define USB_DEVICE_BROADCOM_BCM57761	0x16b0		/* BCM57761 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM57781	0x16b1		/* BCM57781 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM57791	0x16b2		/* BCM57791 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM57786	0x16b3		/* BCM57786 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM57765	0x16b4		/* BCM57765 Integrated Gigabit Ethernet */
#define USB_DEVICE_BROADCOM_BCM57785	0x16b5		/* BCM57785 Integrated Gigabit Ethernet */
#define USB_DEVICE_BROADCOM_BCM57795	0x16b6		/* BCM57795 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM57782	0x16b7		/* BCM57782 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5702_ALT	0x16c6		/* BCM5702 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5703_ALT	0x16c7		/* BCM5703 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5781	0x16dd		/* BCM5781 Integrated Gigabit Ethernet */
#define USB_DEVICE_BROADCOM_BCM5753	0x16f7		/* BCM5753 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5753M	0x16fd		/* BCM5753M 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5753F	0x16fe		/* BCM5753F 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5903M	0x16ff		/* BCM5903M 10/100/1000 Ethernet */
#define USB_DEVICE_BROADCOM_BCM4401_B0	0x170c		/* BCM4401-B0 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5901	0x170d		/* BCM5901 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5901A2	0x170e		/* BCM5901A 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_BCM5906	0x1712		/* BCM5906 NetLink Fast Ethernet */
#define USB_DEVICE_BROADCOM_BCM5906M	0x1713		/* BCM5906M NetLink Fast Ethernet */
#define USB_DEVICE_BROADCOM_BCM4303	0x4301		/* BCM4303 */
#define USB_DEVICE_BROADCOM_BCM4307	0x4307		/* BCM4307 */
#define USB_DEVICE_BROADCOM_BCM4311	0x4311		/* BCM4311 2.4GHz */
#define USB_DEVICE_BROADCOM_BCM4312	0x4312		/* BCM4312 Dualband */
#define USB_DEVICE_BROADCOM_BCM4313	0x4313		/* BCM4313 5GHz */
#define USB_DEVICE_BROADCOM_BCM4315	0x4315		/* BCM4315 2.4GHz */
#define USB_DEVICE_BROADCOM_BCM4318	0x4318		/* BCM4318 AirForce One 54g */
#define USB_DEVICE_BROADCOM_BCM4319	0x4319		/* BCM4319 */
#define USB_DEVICE_BROADCOM_BCM4306	0x4320		/* BCM4306 */
#define USB_DEVICE_BROADCOM_BCM4306_2	0x4321		/* BCM4306 */
#define USB_DEVICE_BROADCOM_BCM4322	0x4322		/* BCM4322 */
#define USB_DEVICE_BROADCOM_BCM4309	0x4324		/* BCM4309 */
#define USB_DEVICE_BROADCOM_BCM43XG	0x4325		/* BCM43XG */
#define USB_DEVICE_BROADCOM_BCM4328	0x4328		/* BCM4328 802.11a/b/g/n */
#define USB_DEVICE_BROADCOM_BCM4329	0x4329		/* BCM4329 802.11b/g/n */
#define USB_DEVICE_BROADCOM_BCM432A	0x432a		/* BCM432A 802.11 */
#define USB_DEVICE_BROADCOM_BCM432B	0x432b		/* BCM432B 802.11a/b/g/n */
#define USB_DEVICE_BROADCOM_BCM432C	0x432c		/* BCM432C 802.11b/g/n */
#define USB_DEVICE_BROADCOM_BCM432D	0x432d		/* BCM432D 802.11 */
#define USB_DEVICE_BROADCOM_BCM43224	0x4353		/* BCM43224 Dualband 802.11 */
#define USB_DEVICE_BROADCOM_BCM43225	0x4357		/* BCM43225 2.4GHz 802.11 */
#define USB_DEVICE_BROADCOM_BCM43227	0x4358		/* BCM43227 2.4GHz 802.11 */
#define USB_DEVICE_BROADCOM_BCM43228	0x4359		/* BCM43228 Dualband 802.11 */
#define USB_DEVICE_BROADCOM_BCM4401	0x4401		/* BCM4401 10/100 Ethernet */
#define USB_DEVICE_BROADCOM_5801	0x5801		/* 5801 Security Processor */
#define USB_DEVICE_BROADCOM_5802	0x5802		/* 5802 Security Processor */
#define USB_DEVICE_BROADCOM_5805	0x5805		/* 5805 Security Processor */
#define USB_DEVICE_BROADCOM_5820	0x5820		/* 5820 Security Processor */
#define USB_DEVICE_BROADCOM_5821	0x5821		/* 5821 Security Processor */
#define USB_DEVICE_BROADCOM_5822	0x5822		/* 5822 Security Processor */
#define USB_DEVICE_BROADCOM_5823	0x5823		/* 5823 Security Processor */
#define USB_DEVICE_BROADCOM_5825	0x5825		/* 5825 Security Processor */
#define USB_DEVICE_BROADCOM_5860	0x5860		/* 5860 Security Processor */
#define USB_DEVICE_BROADCOM_5861	0x5861		/* 5861 Security Processor */
#define USB_DEVICE_BROADCOM_5862	0x5862		/* 5862 Security Processor */

/* Brooktree products */
#define USB_DEVICE_BROOKTREE_BT848	0x0350		/* Bt848 Video Capture */
#define USB_DEVICE_BROOKTREE_BT849	0x0351		/* Bt849 Video Capture */
#define USB_DEVICE_BROOKTREE_BT878	0x036e		/* Bt878 Video Capture */
#define USB_DEVICE_BROOKTREE_BT879	0x036f		/* Bt879 Video Capture */
#define USB_DEVICE_BROOKTREE_BT880	0x0370		/* Bt880 Video Capture */
#define USB_DEVICE_BROOKTREE_BT878A	0x0878		/* Bt878 Video Capture (Audio Section) */
#define USB_DEVICE_BROOKTREE_BT879A	0x0879		/* Bt879 Video Capture (Audio Section) */
#define USB_DEVICE_BROOKTREE_BT880A	0x0880		/* Bt880 Video Capture (Audio Section) */
#define USB_DEVICE_BROOKTREE_BT8474	0x8474		/* Bt8474 Multichannel HDLC Controller */

/* BusLogic products */
#define USB_DEVICE_BUSLOGIC_MULTIMASTER_NC	0x0140		/* MultiMaster NC */
#define USB_DEVICE_BUSLOGIC_MULTIMASTER	0x1040		/* MultiMaster */
#define USB_DEVICE_BUSLOGIC_FLASHPOINT	0x8130		/* FlashPoint */

/* c't Magazin products */
#define USB_DEVICE_C4T_GPUSB	0x6773		/* GPUSB */

/* Cavium products */
#define USB_DEVICE_CAVIUM_NITROX	0x0001		/* Nitrox XL */

/* Chelsio products */
#define USB_DEVICE_CHELSIO_T302E	0x0021		/* T302e */
#define USB_DEVICE_CHELSIO_T310E	0x0022		/* T310e */
#define USB_DEVICE_CHELSIO_T320X	0x0023		/* T320x */
#define USB_DEVICE_CHELSIO_T302X	0x0024		/* T302x */
#define USB_DEVICE_CHELSIO_T320E	0x0025		/* T320e */
#define USB_DEVICE_CHELSIO_T310X	0x0026		/* T310x */
#define USB_DEVICE_CHELSIO_T3B10	0x0030		/* T3B10 */
#define USB_DEVICE_CHELSIO_T3B20	0x0031		/* T3B20 */
#define USB_DEVICE_CHELSIO_T3B02	0x0032		/* T3B02 */

/* Chips and Technologies products */
#define USB_DEVICE_CHIPS_64310	0x00b8		/* 64310 */
#define USB_DEVICE_CHIPS_69000	0x00c0		/* 69000 */
#define USB_DEVICE_CHIPS_65545	0x00d8		/* 65545 */
#define USB_DEVICE_CHIPS_65548	0x00dc		/* 65548 */
#define USB_DEVICE_CHIPS_65550	0x00e0		/* 65550 */
#define USB_DEVICE_CHIPS_65554	0x00e4		/* 65554 */
#define USB_DEVICE_CHIPS_69030	0x0c30		/* 69030 */

/* Chrysalis products */
#define USB_DEVICE_CHRYSALIS_LUNAVPN	0x0001		/* LunaVPN */

/* Cirrus Logic products */
#define USB_DEVICE_CIRRUS_CL_GD7548	0x0038		/* CL-GD7548 */
#define USB_DEVICE_CIRRUS_CL_GD5430	0x00a0		/* CL-GD5430 */
#define USB_DEVICE_CIRRUS_CL_GD5434_4	0x00a4		/* CL-GD5434-4 */
#define USB_DEVICE_CIRRUS_CL_GD5434_8	0x00a8		/* CL-GD5434-8 */
#define USB_DEVICE_CIRRUS_CL_GD5436	0x00ac		/* CL-GD5436 */
#define USB_DEVICE_CIRRUS_CL_GD5446	0x00b8		/* CL-GD5446 */
#define USB_DEVICE_CIRRUS_CL_GD5480	0x00bc		/* CL-GD5480 */
#define USB_DEVICE_CIRRUS_CL_PD6729	0x1100		/* CL-PD6729 */
#define USB_DEVICE_CIRRUS_CL_PD6832	0x1110		/* CL-PD6832 USB-CardBus Bridge */
#define USB_DEVICE_CIRRUS_CL_PD6833	0x1113		/* CL-PD6833 USB-CardBus Bridge */
#define USB_DEVICE_CIRRUS_CL_GD7542	0x1200		/* CL-GD7542 */
#define USB_DEVICE_CIRRUS_CL_GD7543	0x1202		/* CL-GD7543 */
#define USB_DEVICE_CIRRUS_CL_GD7541	0x1204		/* CL-GD7541 */
#define USB_DEVICE_CIRRUS_CL_CD4400	0x4400		/* CL-CD4400 Communications Controller */
#define USB_DEVICE_CIRRUS_CS4610	0x6001		/* CS4610 SoundFusion Audio Accelerator */
#define USB_DEVICE_CIRRUS_CS4280	0x6003		/* CS4280 CrystalClear Audio Interface */
#define USB_DEVICE_CIRRUS_CS4615	0x6004		/* CS4615 */
#define USB_DEVICE_CIRRUS_CS4281	0x6005		/* CS4281 CrystalClear Audio Interface */

/* Adaptec's AAR-1210SA serial ATA RAID controller uses the CMDTECH chip */
#define USB_DEVICE_CMDTECH_AAR_1210SA	0x0240		/* AAR-1210SA SATA RAID Controller */
/* CMD Technology products -- info gleaned from their web site */
#define USB_DEVICE_CMDTECH_640	0x0640		/* USB0640 */
/* No data on the CMD Tech. web site for the following as of Mar. 3 '98 */
#define USB_DEVICE_CMDTECH_642	0x0642		/* USB0642 */
/* datasheets available from www.cmd.com for the followings */
#define USB_DEVICE_CMDTECH_643	0x0643		/* USB0643 */
#define USB_DEVICE_CMDTECH_646	0x0646		/* USB0646 */
#define USB_DEVICE_CMDTECH_647	0x0647		/* USB0647 */
#define USB_DEVICE_CMDTECH_648	0x0648		/* USB0648 */
#define USB_DEVICE_CMDTECH_649	0x0649		/* USB0649 */

/* Inclusion of 'A' in the following entry is probably wrong. */
/* No data on the CMD Tech. web site for the following as of Mar. 3 '98 */
#define USB_DEVICE_CMDTECH_240	0x0240		/* Sil240 SATALink */
#define USB_DEVICE_CMDTECH_650A	0x0650		/* USB0650A */
#define USB_DEVICE_CMDTECH_670	0x0670		/* USB0670 */
#define USB_DEVICE_CMDTECH_673	0x0673		/* USB0673 */
#define USB_DEVICE_CMDTECH_680	0x0680		/* SiI0680 */
#define USB_DEVICE_CMDTECH_3112	0x3112		/* SiI3112 SATALink */
#define USB_DEVICE_CMDTECH_3114	0x3114		/* SiI3114 SATALink */
#define USB_DEVICE_CMDTECH_3124	0x3124		/* SiI3124 SATALink */
#define USB_DEVICE_CMDTECH_3132	0x3132		/* SiI3132 SATALink */
#define USB_DEVICE_CMDTECH_3512	0x3512		/* SiI3512 SATALink */
#define USB_DEVICE_CMDTECH_3531	0x3531		/* SiI3531 SATALink */

/* C-Media products */
#define USB_DEVICE_CMEDIA_CMI8338A	0x0100		/* CMI8338A USB Audio Device */
#define USB_DEVICE_CMEDIA_CMI8338B	0x0101		/* CMI8338B USB Audio Device */
#define USB_DEVICE_CMEDIA_CMI8738	0x0111		/* CMI8738/C3DX USB Audio Device */
#define USB_DEVICE_CMEDIA_CMI8738B	0x0112		/* CMI8738B USB Audio Device */
#define USB_DEVICE_CMEDIA_HSP56	0x0211		/* HSP56 Audiomodem Riser */

/* Cogent Data Technologies products */
#define USB_DEVICE_COGENT_EM110TX	0x1400		/* EX110TX USB Fast Ethernet Adapter */

/* Cologne Chip Designs */
#define USB_DEVICE_COLOGNECHIP_HFC	0x2bd0		/* HFC-S */

/* COMPAL products */
#define USB_DEVICE_COMPAL_38W2	0x0011		/* 38W2 OEM Notebook */

/* Compaq products */
#define USB_DEVICE_COMPAQ_USB_EISA_BRIDGE	0x0001		/* USB-EISA Bridge */
#define USB_DEVICE_COMPAQ_USB_ISA_BRIDGE	0x0002		/* USB-ISA Bridge */
#define USB_DEVICE_COMPAQ_TRIFLEX1	0x1000		/* Triflex Host-USB Bridge */
#define USB_DEVICE_COMPAQ_TRIFLEX2	0x2000		/* Triflex Host-USB Bridge */
#define USB_DEVICE_COMPAQ_QVISION_V0	0x3032		/* QVision */
#define USB_DEVICE_COMPAQ_QVISION_1280P	0x3033		/* QVision 1280/p */
#define USB_DEVICE_COMPAQ_QVISION_V2	0x3034		/* QVision */
#define USB_DEVICE_COMPAQ_TRIFLEX4	0x4000		/* Triflex Host-USB Bridge */
#define USB_DEVICE_COMPAQ_CSA5300	0x4070		/* Smart Array 5300 */
#define USB_DEVICE_COMPAQ_CSA5i	0x4080		/* Smart Array 5i */
#define USB_DEVICE_COMPAQ_CSA532	0x4082		/* Smart Array 532 */
#define USB_DEVICE_COMPAQ_CSA5312	0x4083		/* Smart Array 5312 */
#define USB_DEVICE_COMPAQ_CSA6i	0x4091		/* Smart Array 6i */
#define USB_DEVICE_COMPAQ_CSA641	0x409a		/* Smart Array 641 */
#define USB_DEVICE_COMPAQ_CSA642	0x409b		/* Smart Array 642 */
#define USB_DEVICE_COMPAQ_CSA6400	0x409c		/* Smart Array 6400 */
#define USB_DEVICE_COMPAQ_CSA6400EM	0x409d		/* Smart Array 6400 EM */
#define USB_DEVICE_COMPAQ_CSA6422	0x409e		/* Smart Array 6422 */
#define USB_DEVICE_COMPAQ_CSA64XX	0x0046		/* Smart Array 64xx */
#define USB_DEVICE_COMPAQ_USB	0x7020		/* USB Controller */
#define USB_DEVICE_COMPAQ_ASMC	0xa0f0		/* Advanced Systems Management Controller */
/* MediaGX Cx55x0 built-in OHCI seems to have this ID */
#define USB_DEVICE_COMPAQ_USB_MEDIAGX	0xa0f8		/* USB Controller */
#define USB_DEVICE_COMPAQ_SMART2P	0xae10		/* SMART2P RAID */
#define USB_DEVICE_COMPAQ_N100TX	0xae32		/* Netelligent 10/100 TX */
#define USB_DEVICE_COMPAQ_N10T2	0xb012		/* Netelligent 10 T/2 UTP/Coax */
#define USB_DEVICE_COMPAQ_INT100TX	0xb030		/* Integrated Netelligent 10/100 TX */
#define USB_DEVICE_COMPAQ_N10T	0xae34		/* Netelligent 10 T */
#define USB_DEVICE_COMPAQ_IntNF3P	0xae35		/* Integrated NetFlex 3/P */
#define USB_DEVICE_COMPAQ_DPNet100TX	0xae40		/* Dual Port Netelligent 10/100 TX */
#define USB_DEVICE_COMPAQ_IntPL100TX	0xae43		/* ProLiant Integrated Netelligent 10/100 TX */
#define USB_DEVICE_COMPAQ_DP4000	0xb011		/* Deskpro 4000 5233MMX */
#define USB_DEVICE_COMPAQ_CSA5300_2	0xb060		/* Smart Array 5300 rev. 2 */
#define USB_DEVICE_COMPAQ_PRESARIO56XX	0xb0b8		/* Presario 56xx */
#define USB_DEVICE_COMPAQ_M700	0xb112		/* Armada M700 */
#define USB_DEVICE_COMPAQ_CSA5i_2	0xb178		/* Smart Array 5i/532 rev. 2 */
#define USB_DEVICE_COMPAQ_NF3P_BNC	0xf150		/* NetFlex 3/P w/ BNC */
#define USB_DEVICE_COMPAQ_NF3P	0xf130		/* NetFlex 3/P */

/* Compex products - XXX better descriptions */
#define USB_DEVICE_COMPEX_NE2KETHER	0x1401		/* Ethernet */
#define USB_DEVICE_COMPEX_RL100ATX	0x2011		/* RL100-ATX 10/100 Ethernet */
#define USB_DEVICE_COMPEX_RL100TX	0x9881		/* RL100-TX 10/100 Ethernet */

/* Comtrol products */
#define USB_DEVICE_COMTROL_ROCKETPORT32EXT	0x0001		/* RocketPort 32 Port External */
#define USB_DEVICE_COMTROL_ROCKETPORT8EXT	0x0002		/* RocketPort 8 Port External */
#define USB_DEVICE_COMTROL_ROCKETPORT16EXT	0x0003		/* RocketPort 16 Port External */
#define USB_DEVICE_COMTROL_ROCKETPORT4QUAD	0x0004		/* RocketPort 4 Port w/ Quad Cable */
#define USB_DEVICE_COMTROL_ROCKETPORT8OCTA	0x0005		/* RocketPort 8 Port w/ Octa Cable */
#define USB_DEVICE_COMTROL_ROCKETPORT8RJ	0x0006		/* RocketPort 8 Port w/ RJ11s */
#define USB_DEVICE_COMTROL_ROCKETPORT4RJ	0x0007		/* RocketPort 4 Port w/ RJ11s */
#define USB_DEVICE_COMTROL_ROCKETPORT8DB	0x0008		/* RocketPort 8 Port w/ DB78 */
#define USB_DEVICE_COMTROL_ROCKETPORT16DB	0x0009		/* RocketPort 16 Port w/ DB78 */
#define USB_DEVICE_COMTROL_ROCKETPORTP4	0x000a		/* RocketPort Plus 4 Port */
#define USB_DEVICE_COMTROL_ROCKETPORTP8	0x000b		/* RocketPort Plus 8 Port */
#define USB_DEVICE_COMTROL_ROCKETMODEM6	0x000c		/* RocketModem 6 Port */
#define USB_DEVICE_COMTROL_ROCKETMODEM4	0x000d		/* RocketModem 4 Port */
#define USB_DEVICE_COMTROL_ROCKETPORTP232	0x000e		/* RocketPort 2 Port RS232 */
#define USB_DEVICE_COMTROL_ROCKETPORTP422	0x000f		/* RocketPort 2 Port RS422 */
#define USB_DEVICE_COMTROL_ROCKETPORT550811A	0x8010		/* RocketPort 550/8 RJ11 part A */
#define USB_DEVICE_COMTROL_ROCKETPORT550811B	0x8011		/* RocketPort 550/8 RJ11 part B */
#define USB_DEVICE_COMTROL_ROCKETPORT5508OA	0x8012		/* RocketPort 550/8 Octa part A */
#define USB_DEVICE_COMTROL_ROCKETPORT5508OB	0x8013		/* RocketPort 550/8 Octa part B */
#define USB_DEVICE_COMTROL_ROCKETPORT5504	0x8014		/* RocketPort 550/4 */
#define USB_DEVICE_COMTROL_ROCKETPORT550Q	0x8015		/* RocketPort 550/Quad */
#define USB_DEVICE_COMTROL_ROCKETPORT55016A	0x8016		/* RocketPort 550/16 part A */
#define USB_DEVICE_COMTROL_ROCKETPORT55016B	0x8017		/* RocketPort 550/16 part B */
#define USB_DEVICE_COMTROL_ROCKETPORT5508A	0x8018		/* RocketPort 550/8 part A */
#define USB_DEVICE_COMTROL_ROCKETPORT5508B	0x8019		/* RocketPort 550/8 part B */

/* Conexant Systems products */
#define USB_DEVICE_CONEXANT_SOFTK56	0x2443		/* SoftK56 USB Software Modem */
#define USB_DEVICE_CONEXANT_56KFAXMODEM	0x1085		/* HW 56K Fax Modem */
#define USB_DEVICE_CONEXANT_LANFINITY	0x1803		/* LANfinity MiniUSB 10/100 Ethernet */
#define USB_DEVICE_CONEXANT_CX2388X	0x8800		/* CX23880/1/2/3 USB Video/Audio Decoder */
#define USB_DEVICE_CONEXANT_CX2388XAUDIO	0x8801		/* CX23880/1/2/3 USB Audio Port */
#define USB_DEVICE_CONEXANT_CX2388XMPEG	0x8802		/* CX23880/1/2/3 USB MPEG Port */
#define USB_DEVICE_CONEXANT_CX2388XIR	0x8804		/* CX23880/1/2/3 USB IR Port */
#define USB_DEVICE_CONEXANT_CX23885	0x8852		/* CX23885 */

/* Contaq Microsystems products */
#define USB_DEVICE_CONTAQ_82C599	0x0600		/* 82C599 USB-VLB Bridge */
#define USB_DEVICE_CONTAQ_82C693	0xc693		/* 82C693 USB-ISA Bridge */

/* Corega products */
#define USB_DEVICE_COREGA_CB_TXD	0xa117		/* FEther CB-TXD 10/100 Ethernet */
#define USB_DEVICE_COREGA_2CB_TXD	0xa11e		/* FEther II CB-TXD 10/100 Ethernet */
#define USB_DEVICE_COREGA_LAUSBGT	0xc107		/* CG-LAUSBGT */

/* Corollary Products */
#define USB_DEVICE_COROLLARY_CBUSII_USBB	0x0014		/* \"C-Bus II\"-USB Bridge */

/* Creative Labs products */
#define USB_DEVICE_CREATIVELABS_SBLIVE	0x0002		/* SBLive! EMU 10000 */
#define USB_DEVICE_CREATIVELABS_AWE64D	0x0003		/* SoundBlaster AWE64D */
#define USB_DEVICE_CREATIVELABS_AUDIGY	0x0004		/* SB Audigy EMU 10000 */
#define USB_DEVICE_CREATIVELABS_XFI	0x0005		/* SoundBlaster X-Fi */
#define USB_DEVICE_CREATIVELABS_SBLIVE2	0x0006		/* SBLive! EMU 10000 */
#define USB_DEVICE_CREATIVELABS_SBAUDIGYLS	0x0007		/* SB Audigy LS */
#define USB_DEVICE_CREATIVELABS_SBAUDIGY4	0x0008		/* SB Audigy 4 */
#define USB_DEVICE_CREATIVELABS_FIWIRE	0x4001		/* Firewire */
#define USB_DEVICE_CREATIVELABS_SBJOY	0x7002		/* USB Gameport Joystick */
#define USB_DEVICE_CREATIVELABS_AUDIGIN	0x7003		/* SoundBlaster Audigy Digital */
#define USB_DEVICE_CREATIVELABS_SBJOY2	0x7004		/* USB Gameport Joystick */
#define USB_DEVICE_CREATIVELABS_SBJOY3	0x7005		/* USB Gameport Joystick */
#define USB_DEVICE_CREATIVELABS_EV1938	0x8938		/* Ectiva 1938 */

/* Cyclades products */
#define USB_DEVICE_CYCLADES_CYCLOMY_1	0x0100		/* Cyclom-Y below 1M */
#define USB_DEVICE_CYCLADES_CYCLOMY_2	0x0101		/* Cyclom-Y above 1M */
#define USB_DEVICE_CYCLADES_CYCLOM4Y_1	0x0102		/* Cyclom-4Y below 1M */
#define USB_DEVICE_CYCLADES_CYCLOM4Y_2	0x0103		/* Cyclom-4Y above 1M */
#define USB_DEVICE_CYCLADES_CYCLOM8Y_1	0x0104		/* Cyclom-8Y below 1M */
#define USB_DEVICE_CYCLADES_CYCLOM8Y_2	0x0105		/* Cyclom-8Y above 1M */
#define USB_DEVICE_CYCLADES_CYCLOMZ_1	0x0200		/* Cyclom-Z below 1M */
#define USB_DEVICE_CYCLADES_CYCLOMZ_2	0x0201		/* Cyclom-Z above 1M */

/* Cyclone Microsystems products */
#define USB_DEVICE_CYCLONE_USB_700	0x0700		/* IQ80310 (USB-700) */

/* Cyrix (now National) products */
#define USB_DEVICE_CYRIX_MEDIAGX_PCHB	0x0001		/* MediaGX Built-in USB Host Controller */
#define USB_DEVICE_CYRIX_CX5520_USBB	0x0002		/* Cx5520 I/O Companion */
#define USB_DEVICE_CYRIX_CX5530_USBB	0x0100		/* Cx5530 I/O Companion Multi-Function South Bridge */
#define USB_DEVICE_CYRIX_CX5530_SMI	0x0101		/* Cx5530 I/O Companion (SMI Status and ACPI Timer) */
#define USB_DEVICE_CYRIX_CX5530_IDE	0x0102		/* Cx5530 I/O Companion (IDE Controller) */
#define USB_DEVICE_CYRIX_CX5530_AUDIO	0x0103		/* Cx5530 I/O Companion (XpressAUDIO) */
#define USB_DEVICE_CYRIX_CX5530_VIDEO	0x0104		/* Cx5530 I/O Companion (Video Controller) */

/* Datum Inc. Bancomm-Timing Division products */
#define USB_DEVICE_DATUM_BC635USB_U	0x4013		/* BC635USB-U TC & FREQ. Processor */

/* Davicom Semiconductor products */
#define USB_DEVICE_DAVICOM_DM9102	0x9102		/* DM9102 10/100 Ethernet */

/* Decision Computer Inc */
#define USB_DEVICE_DCI_AUSB4	0x0001		/* PCCOM 4-port */
#define USB_DEVICE_DCI_AUSB8	0x0002		/* PCCOM 8-port */
#define USB_DEVICE_DCI_AUSB2	0x0004		/* PCCOM 2-port */

/* DEC products */
#define USB_DEVICE_DEC_21050	0x0001		/* DC21050 USB-USB Bridge */
#define USB_DEVICE_DEC_21040	0x0002		/* DC21040 (\"Tulip\") Ethernet */
#define USB_DEVICE_DEC_21030	0x0004		/* DC21030 (\"TGA\") */
#define USB_DEVICE_DEC_NVRAM	0x0007		/* Zephyr NV-RAM */
#define USB_DEVICE_DEC_KZPSA	0x0008		/* KZPSA */
#define USB_DEVICE_DEC_21140	0x0009		/* DC21140 (\"FasterNet\") 10/100 Ethernet */
#define USB_DEVICE_DEC_PBXGB	0x000d		/* TGA2 */
#define USB_DEVICE_DEC_DEFPA	0x000f		/* DEFPA */
/* product DEC ??? 0x0010	??? VME Interface */
#define USB_DEVICE_DEC_21041	0x0014		/* DC21041 (\"Tulip Plus\") Ethernet */
#define USB_DEVICE_DEC_DGLPB	0x0016		/* DGLPB (\"OPPO\") */
#define USB_DEVICE_DEC_21142	0x0019		/* DC21142/21143 10/100 Ethernet */
#define USB_DEVICE_DEC_21052	0x0021		/* DC21052 USB-USB Bridge */
#define USB_DEVICE_DEC_21150	0x0022		/* DC21150 USB-USB Bridge */
#define USB_DEVICE_DEC_21152	0x0024		/* DC21152 USB-USB Bridge */
#define USB_DEVICE_DEC_21153	0x0025		/* DC21153 USB-USB Bridge */
#define USB_DEVICE_DEC_21154	0x0026		/* DC21154 USB-USB Bridge */
#define USB_DEVICE_DEC_21554	0x0046		/* DC21554 USB-USB Bridge */
#define USB_DEVICE_DEC_SWXCR	0x1065		/* SWXCR RAID */

/* Dell Computer products */
#define USB_DEVICE_DELL_PERC_2SI	0x0001		/* PERC 2/Si */
#define USB_DEVICE_DELL_PERC_3DI	0x0002		/* PERC 3/Di */
#define USB_DEVICE_DELL_PERC_3SI	0x0003		/* PERC 3/Si */
#define USB_DEVICE_DELL_PERC_3SI_2	0x0004		/* PERC 3/Si */
#define USB_DEVICE_DELL_PERC_3DI_2	0x0008		/* PERC 3/Di */
#define USB_DEVICE_DELL_PERC_3DI_3	0x000a		/* PERC 3/Di */
#define USB_DEVICE_DELL_PERC_4DI	0x000e		/* PERC 4/Di */
#define USB_DEVICE_DELL_PERC_4DI_2	0x000f		/* PERC 4/Di */
#define USB_DEVICE_DELL_PERC_4ESI	0x0013		/* PERC 4e/Si */
#define USB_DEVICE_DELL_PERC_5	0x0015		/* PERC 5 */
#define USB_DEVICE_DELL_PERC_6	0x0060		/* PERC 6 */
#define USB_DEVICE_DELL_PERC_3DI_2_SUB	0x00cf		/* PERC 3/Di */
#define USB_DEVICE_DELL_PERC_3SI_2_SUB	0x00d0		/* PERC 3/Si */
#define USB_DEVICE_DELL_PERC_3DI_SUB2	0x00d1		/* PERC 3/Di */
#define USB_DEVICE_DELL_PERC_3DI_SUB3	0x00d9		/* PERC 3/Di */
#define USB_DEVICE_DELL_PERC_3DI_3_SUB	0x0106		/* PERC 3/Di */
#define USB_DEVICE_DELL_PERC_3DI_3_SUB2	0x011b		/* PERC 3/Di */
#define USB_DEVICE_DELL_PERC_3DI_3_SUB3	0x0121		/* PERC 3/Di */
#define USB_DEVICE_DELL_PERC_5_1	0x1f01		/* PERC 5/e */
#define USB_DEVICE_DELL_PERC_5_2	0x1f02		/* PERC 5/i */
#define USB_DEVICE_DELL_CERC_1_5	0x0291		/* CERC SATA RAID 1.5/6ch */

/* Delta products */
#define USB_DEVICE_DELTA_8139	0x1360		/* 8139 Ethernet */
#define USB_DEVICE_DELTA_RHINEII	0x1320		/* Rhine II 10/100 Ethernet */

/* Diamond products */
#define USB_DEVICE_DIAMOND_VIPER	0x9001		/* Viper/USB */

/* Digi International Products */
#define USB_DEVICE_DIGI_ACCELEPORT8R920	0x0027		/* AccelePort 8r 920 8-port serial */
#define USB_DEVICE_DIGI_NEO4	0x00b0		/* Neo 4-port */
#define USB_DEVICE_DIGI_NEO8	0x00b1		/* Neo 8-port */
#define USB_DEVICE_DIGI_NEO8_USBE	0x00f0		/* Neo 8-port (USBe) */

/* D-Link Systems products */
#define USB_DEVICE_DLINK_DL1002	0x1002		/* DL-1002 10/100 Ethernet */
#define USB_DEVICE_DLINK_DFE530TXPLUS	0x1300		/* DFE-530TXPLUS 10/100 Ethernet */
#define USB_DEVICE_DLINK_DFE690TXD	0x1340		/* DFE-690TXD 10/100 Ethernet */
#define USB_DEVICE_DLINK_DWL610	0x3300		/* DWL-610 802.11b WLAN */
#define USB_DEVICE_DLINK_DL4000	0x4000		/* DL-4000 Gigabit Ethernet */
#define USB_DEVICE_DLINK_DGE550SX	0x4001		/* DGE-550SX */
#define USB_DEVICE_DLINK_DGE528T	0x4300		/* DGE-528T Gigabit Ethernet */
#define USB_DEVICE_DLINK_DGE560T	0x4b00		/* DGE-560T Gigabit Ethernet */
#define USB_DEVICE_DLINK_DGE560T_2	0x4b01		/* DGE-560T_2 Gigabit Ethernet */
#define USB_DEVICE_DLINK_DGE560SX	0x4b02		/* DGE-560SX */
#define USB_DEVICE_DLINK_DGE530T	0x4c00		/* DGE-530T Gigabit Ethernet */

/* Distributed Processing Technology products */
#define USB_DEVICE_DPT_SC_RAID	0xa400		/* SmartCache/SmartRAID (EATA) */
#define USB_DEVICE_DPT_I960_PPB	0xa500		/* USB-USB Bridge */
#define USB_DEVICE_DPT_RAID_I2O	0xa501		/* SmartRAID (I2O) */
#define USB_DEVICE_DPT_RAID_2005S	0xa511		/* Zero Channel SmartRAID (I2O) */
#define USB_DEVICE_DPT_MEMCTLR	0x1012		/* Memory Controller */

/* Dolphin products */
#define USB_DEVICE_DOLPHIN_USBSCI32	0x0658		/* USB-SCI Bridge (32-bit, 33 MHz) */
#define USB_DEVICE_DOLPHIN_USBSCI64	0xd665		/* USB-SCI Bridge (64-bit, 33 MHz) */
#define USB_DEVICE_DOLPHIN_USBSCI66	0xd667		/* USB-SCI Bridge (64-bit, 66 MHz) */

/* Domex products */
#define USB_DEVICE_DOMEX_USBSCSI	0x0001		/* DMX-3191D */

/* Dynalink products */
#define USB_DEVICE_DYNALINK_IS64PH	0x1702		/* IS64PH ISDN Adapter */

/* ELSA products */
#define USB_DEVICE_ELSA_QS1USB	0x1000		/* QuickStep 1000 ISDN Card */
#define USB_DEVICE_ELSA_GLORIAXL	0x8901		/* Gloria XL 1624 */

/* Emulex products */
#define USB_DEVICE_EMULEX_LP6000	0x1ae5		/* LP6000 FibreChannel Adapter */
#define USB_DEVICE_EMULEX_LP952	0xf095		/* LP952 FibreChannel Adapter */
#define USB_DEVICE_EMULEX_LP982	0xf098		/* LP982 FibreChannel Adapter */
#define USB_DEVICE_EMULEX_LP101	0xf0a1		/* LP101 FibreChannel Adapter */
#define USB_DEVICE_EMULEX_LP7000	0xf700		/* LP7000 FibreChannel Adapter */
#define USB_DEVICE_EMULEX_LP8000	0xf800		/* LP8000 FibreChannel Adapter */
#define USB_DEVICE_EMULEX_LP9000	0xf900		/* LP9000 FibreChannel Adapter */
#define USB_DEVICE_EMULEX_LP9802	0xf980		/* LP9802 FibreChannel Adapter */
#define USB_DEVICE_EMULEX_LP10000	0xfa00		/* LP10000 FibreChannel Adapter */

/* ENE Technology products */
#define USB_DEVICE_ENE_MCR510	0x0510		/* MCR510 USB Memory Card Reader Controller */
#define USB_DEVICE_ENE_CB712	0x0550		/* CB712/714/810 USB SD Card Reader Controller */
#define USB_DEVICE_ENE_CB1211	0x1211		/* CB1211 CardBus Controller */
#define USB_DEVICE_ENE_CB1225	0x1225		/* CB1225 CardBus Controller */
#define USB_DEVICE_ENE_CB1410	0x1410		/* CB1410 CardBus Controller */
#define USB_DEVICE_ENE_CB710	0x1411		/* CB710 CardBus Controller */
#define USB_DEVICE_ENE_CB1420	0x1420		/* CB1420 CardBus Controller */
#define USB_DEVICE_ENE_CB720	0x1421		/* CB720 CardBus Controller */

/* Ensoniq products */
#define USB_DEVICE_ENSONIQ_AUDIOUSB	0x5000		/* AudioUSB */
#define USB_DEVICE_ENSONIQ_AUDIOUSB97	0x1371		/* AudioUSB 97 */
#define USB_DEVICE_ENSONIQ_CT5880	0x5880		/* CT5880 */

/* Equinox Systems product */
#define USB_DEVICE_EQUINOX_SST64P	0x0808		/* SST-64P Adapter */
#define USB_DEVICE_EQUINOX_SST128P	0x1010		/* SST-128P Adapter */
#define USB_DEVICE_EQUINOX_SST16P_1	0x80c0		/* SST-16P Adapter */
#define USB_DEVICE_EQUINOX_SST16P_2	0x80c4		/* SST-16P Adapter */
#define USB_DEVICE_EQUINOX_SST16P_3	0x80c8		/* SST-16P Adapter */
#define USB_DEVICE_EQUINOX_SST4P	0x8888		/* SST-4P Adapter */
#define USB_DEVICE_EQUINOX_SST8P	0x9090		/* SST-8P Adapter */

/* Essential Communications products */
#define USB_DEVICE_ESSENTIAL_RR_HIPPI	0x0001		/* RoadRunner HIPPI Interface */
#define USB_DEVICE_ESSENTIAL_RR_GIGE	0x0005		/* RoadRunner Gig-E Interface */

/* ESS Technology products */
#define USB_DEVICE_ESSTECH_MAESTRO1	0x0100		/* Maestro 1 USB Audio Accelerator */
#define USB_DEVICE_ESSTECH_MAESTRO2	0x1968		/* Maestro 2 USB Audio Accelerator */
#define USB_DEVICE_ESSTECH_SOLO1	0x1969		/* Solo-1 USB AudioDrive */
#define USB_DEVICE_ESSTECH_MAESTRO2E	0x1978		/* Maestro 2E USB Audio Accelerator */
#define USB_DEVICE_ESSTECH_ALLEGRO1	0x1988		/* Allegro-1 USB Audio Accelerator */
#define USB_DEVICE_ESSTECH_MAESTRO3	0x1998		/* Maestro 3 USB Audio Accelerator */
#define USB_DEVICE_ESSTECH_MAESTRO3MODEM	0x1999		/* Maestro 3 Modem */
#define USB_DEVICE_ESSTECH_MAESTRO3_2	0x199a		/* Maestro 3 USB Audio Accelerator */

/* ESS Technology products */
#define USB_DEVICE_ESSTECH2_MAESTRO1	0x0100		/* Maestro 1 USB Audio Accelerator */

/* Eumitcom products */
#define USB_DEVICE_EUMITCOM_WL11000P	0x1100		/* WL11000P USB WaveLAN/IEEE 802.11 */

/* O2 Micro */
#define USB_DEVICE_O2MICRO_00F7	0x00f7		/* Integrated OHCI IEEE 1394 Host Controller */
#define USB_DEVICE_O2MICRO_OZ6729	0x6729		/* OZ6729 USB-PCMCIA Bridge */
#define USB_DEVICE_O2MICRO_OZ6730	0x673A		/* OZ6730 USB-PCMCIA Bridge */
#define USB_DEVICE_O2MICRO_OZ6832	0x6832		/* OZ6832/OZ6833 USB-CardBus Bridge */
#define USB_DEVICE_O2MICRO_OZ6836	0x6836		/* OZ6836/OZ6860 USB-CardBus Bridge */
#define USB_DEVICE_O2MICRO_OZ6872	0x6872		/* OZ6812/OZ6872 USB-CardBus Bridge */
#define USB_DEVICE_O2MICRO_OZ6922	0x6925		/* OZ6922 USB-CardBus Bridge */
#define USB_DEVICE_O2MICRO_OZ6933	0x6933		/* OZ6933 USB-CardBus Bridge */
#define USB_DEVICE_O2MICRO_OZ6972	0x6972		/* OZ6912/OZ6972 USB-CardBus Bridge */
#define USB_DEVICE_O2MICRO_7120	0x7120		/* OZ7120 Integrated MMC/SD Controller */
#define USB_DEVICE_O2MICRO_7130	0x7130		/* OZ7130 Integrated MS/xD/SM Controller */
#define USB_DEVICE_O2MICRO_7223	0x7223		/* OZ711E0 USB-CardBus Bridge */

/* Evans & Sutherland products */
#define USB_DEVICE_ES_FREEDOM	0x0001		/* Freedom USB-GBus Interface */

/* EXAR products */
#define USB_DEVICE_EXAR_XR17D152	0x0152		/* dual-channel Universal USB UART */
#define USB_DEVICE_EXAR_XR17D154	0x0154		/* quad-channel Universal USB UART */
#define USB_DEVICE_EXAR_XR17D158	0x0158		/* octal-channel Universal USB UART */

/* FORE products */
#define USB_DEVICE_FORE_PCA200	0x0210		/* ATM PCA-200 */
#define USB_DEVICE_FORE_PCA200E	0x0300		/* ATM PCA-200e */

/* Forte Media products */
#define USB_DEVICE_FORTEMEDIA_FM801	0x0801		/* 801 Sound */
#define USB_DEVICE_FORTEMEDIA_USBJOY	0x0802		/* USB Gameport Joystick */

/* Fresco Logic products */
#define USB_DEVICE_FRESCO_FL1000	0x1000		/* FL1000 USB3 Host Controller */
#define USB_DEVICE_FRESCO_FL1009	0x1009		/* FL1009 USB3 Host Controller */

/* Future Domain products */
#define USB_DEVICE_FUTUREDOMAIN_TMC_18C30	0x0000		/* TMC-18C30 (36C70) */

/* Fujitsu products */
#define USB_DEVICE_FUJITSU4_PW008GE5	0x11a1		/* PW008GE5 */
#define USB_DEVICE_FUJITSU4_PW008GE4	0x11a2		/* PW008GE4 */
#define USB_DEVICE_FUJITSU4_PP250_450_LAN	0x11cc		/* PRIMEPOWER250/450 LAN */

/* FZ Juelich / ZEL products */
#define USB_DEVICE_FZJZEL_GIGALINK	0x0001		/* Gigabit Link / STR1100 */
#define USB_DEVICE_FZJZEL_PLXHOTLINK	0x0002		/* HOTlink Interface */
#define USB_DEVICE_FZJZEL_COUNTTIME	0x0003		/* Counter / Timer */
#define USB_DEVICE_FZJZEL_PLXCAMAC	0x0004		/* CAMAC Controller */
#define USB_DEVICE_FZJZEL_PROFIBUS	0x0005		/* PROFIBUS Interface */
#define USB_DEVICE_FZJZEL_AMCCHOTLINK	0x0006		/* old HOTlink Interface */

/* Efficient Networks products */
#define USB_DEVICE_EFFICIENTNETS_ENI155PF	0x0000		/* 155P-MF1 ATM (FPGA) */
#define USB_DEVICE_EFFICIENTNETS_ENI155PA	0x0002		/* 155P-MF1 ATM (ASIC) */
#define USB_DEVICE_EFFICIENTNETS_ENI25P	0x0003		/* SpeedStream ENI-25p */
#define USB_DEVICE_EFFICIENTNETS_SS3000	0x0005		/* SpeedStream 3000 */

/* Freescale Semiconductor products */
#define USB_DEVICE_FREESCALE_MPC8548E	0x0012		/* MPC8548E */
#define USB_DEVICE_FREESCALE_MPC8548	0x0013		/* MPC8548 */
#define USB_DEVICE_FREESCALE_MPC8543E	0x0014		/* MPC8543E */
#define USB_DEVICE_FREESCALE_MPC8543	0x0015		/* MPC8543 */
#define USB_DEVICE_FREESCALE_MPC8547E	0x0018		/* MPC8547E */
#define USB_DEVICE_FREESCALE_MPC8545E	0x0019		/* MPC8545E */
#define USB_DEVICE_FREESCALE_MPC8545	0x001a		/* MPC8545 */
#define USB_DEVICE_FREESCALE_MPC8544E	0x0032		/* MPC8544E */
#define USB_DEVICE_FREESCALE_MPC8544	0x0033		/* MPC8544 */
#define USB_DEVICE_FREESCALE_MPC8572E	0x0040		/* MPC8572E */
#define USB_DEVICE_FREESCALE_MPC8572	0x0041		/* MPC8572 */
#define USB_DEVICE_FREESCALE_MPC8536E	0x0050		/* MPC8536E */
#define USB_DEVICE_FREESCALE_MPC8536	0x0051		/* MPC8536 */
#define USB_DEVICE_FREESCALE_P2020E	0x0070		/* P2020E */
#define USB_DEVICE_FREESCALE_P2020	0x0071		/* P2020 */
#define USB_DEVICE_FREESCALE_P2010E	0x0078		/* P2010E */
#define USB_DEVICE_FREESCALE_P2010	0x0079		/* P2010 */
#define USB_DEVICE_FREESCALE_P1020E	0x0100		/* P1021E */
#define USB_DEVICE_FREESCALE_P1020	0x0101		/* P1020 */
#define USB_DEVICE_FREESCALE_P1021E	0x0102		/* P1021E */
#define USB_DEVICE_FREESCALE_P1021	0x0103		/* P1021 */
#define USB_DEVICE_FREESCALE_P1024E	0x0104		/* P1024E */
#define USB_DEVICE_FREESCALE_P1024	0x0105		/* P1024 */
#define USB_DEVICE_FREESCALE_P1025E	0x0106		/* P1025E */
#define USB_DEVICE_FREESCALE_P1025	0x0107		/* P1025 */
#define USB_DEVICE_FREESCALE_P1011E	0x0108		/* P1011E */
#define USB_DEVICE_FREESCALE_P1011	0x0109		/* P1011 */
#define USB_DEVICE_FREESCALE_P1022E	0x0110		/* P1022E */
#define USB_DEVICE_FREESCALE_P1022	0x0111		/* P1022 */
#define USB_DEVICE_FREESCALE_P1013E	0x0118		/* P1013E */
#define USB_DEVICE_FREESCALE_P1013	0x0119		/* P1013 */
#define USB_DEVICE_FREESCALE_P4080E	0x0400		/* P4080E */
#define USB_DEVICE_FREESCALE_P4080	0x0401		/* P4080 */
#define USB_DEVICE_FREESCALE_P4040E	0x0408		/* P4040E */
#define USB_DEVICE_FREESCALE_P4040	0x0409		/* P4040 */
#define USB_DEVICE_FREESCALE_P2040E	0x0410		/* P2040E */
#define USB_DEVICE_FREESCALE_P2040	0x0411		/* P2040 */
#define USB_DEVICE_FREESCALE_P3041E	0x041e		/* P3041E */
#define USB_DEVICE_FREESCALE_P3041	0x041f		/* P3041 */
#define USB_DEVICE_FREESCALE_P5020E	0x0420		/* P5020E */
#define USB_DEVICE_FREESCALE_P5020	0x0421		/* P5020 */
#define USB_DEVICE_FREESCALE_P5010E	0x0428		/* P5010E */
#define USB_DEVICE_FREESCALE_P5010	0x0429		/* P5010 */

/* Marvell products */
#define USB_DEVICE_MARVELL_GT64010A	0x0146		/* GT-64010A System Controller */
#define USB_DEVICE_MARVELL_88F1181	0x1181		/* 88F1181 */
#define USB_DEVICE_MARVELL_88F1281	0x1281		/* 88F1281 SoC Orion2 */
#define USB_DEVICE_MARVELL_88W8300_1	0x1fa6		/* Libertas 88W8300 */
#define USB_DEVICE_MARVELL_88W8310	0x1fa7		/* Libertas 88W8310 */
#define USB_DEVICE_MARVELL_88W8335_1	0x1faa		/* Libertas 88W8335 */
#define USB_DEVICE_MARVELL_88W8335_2	0x1fab		/* Libertas 88W8335 */
#define USB_DEVICE_MARVELL_88SB2211	0x2211		/* 88SB2211 x1 USBe-USB Bridge */
#define USB_DEVICE_MARVELL_88W8300_2	0x2a01		/* Libertas 88W8300 */
#define USB_DEVICE_MARVELL_GT64115	0x4111		/* GT-64115 System Controller */
#define USB_DEVICE_MARVELL_GT64011	0x4146		/* GT-64011 System Controller */
#define USB_DEVICE_MARVELL_SKNET	0x4320		/* SK-NET Gigabit Ethernet */
#define USB_DEVICE_MARVELL_YUKONII_8021CU	0x4340		/* Yukon-II 88E8021CU */
#define USB_DEVICE_MARVELL_YUKONII_8022CU	0x4341		/* Yukon-II 88E8022CU */
#define USB_DEVICE_MARVELL_YUKONII_8061CU	0x4342		/* Yukon-II 88E8061CU */
#define USB_DEVICE_MARVELL_YUKONII_8062CU	0x4343		/* Yukon-II 88E8062CU */
#define USB_DEVICE_MARVELL_YUKONII_8021X	0x4344		/* Yukon-II 88E8021X */
#define USB_DEVICE_MARVELL_YUKONII_8022X	0x4345		/* Yukon-II 88E8022X */
#define USB_DEVICE_MARVELL_YUKONII_8061X	0x4346		/* Yukon-II 88E8061X */
#define USB_DEVICE_MARVELL_YUKONII_8062X	0x4347		/* Yukon-II 88E8062X */
#define USB_DEVICE_MARVELL_YUKON_8035	0x4350		/* Yukon 88E8035 */
#define USB_DEVICE_MARVELL_YUKON_8036	0x4351		/* Yukon 88E8036 */
#define USB_DEVICE_MARVELL_YUKON_8038	0x4352		/* Yukon 88E8038 */
#define USB_DEVICE_MARVELL_YUKON_8039	0x4353		/* Yukon 88E8039 */
#define USB_DEVICE_MARVELL_YUKON_8040	0x4354		/* Yukon 88E8040 */
#define USB_DEVICE_MARVELL_YUKON_C033	0x4356		/* Yukon 88EC033 */
#define USB_DEVICE_MARVELL_YUKON_8052	0x4360		/* Yukon 88E8052 */
#define USB_DEVICE_MARVELL_YUKON_8050	0x4361		/* Yukon 88E8050 */
#define USB_DEVICE_MARVELL_YUKON_8053	0x4362		/* Yukon 88E8053 */
#define USB_DEVICE_MARVELL_YUKON_8055	0x4363		/* Yukon 88E8055 */
#define USB_DEVICE_MARVELL_YUKON_8056	0x4364		/* Yukon 88E8056 */
#define USB_DEVICE_MARVELL_YUKON_1	0x4365		/* Yukon */
#define USB_DEVICE_MARVELL_YUKON_C036	0x4366		/* Yukon 88EC036 */
#define USB_DEVICE_MARVELL_YUKON_C032	0x4367		/* Yukon 88EC032 */
#define USB_DEVICE_MARVELL_YUKON_C034	0x4368		/* Yukon 88EC034 */
#define USB_DEVICE_MARVELL_YUKON_C042	0x4369		/* Yukon 88EC042 */
#define USB_DEVICE_MARVELL_YUKON_C055	0x436a		/* Yukon 88EC055 */
#define USB_DEVICE_MARVELL_GT64120	0x4620		/* GT-64120 System Controller */
#define USB_DEVICE_MARVELL_BELKIN	0x5005		/* Belkin Gigabit Ethernet */
#define USB_DEVICE_MARVELL_88SX5040	0x5040		/* 88SX5040 SATA */
#define USB_DEVICE_MARVELL_88SX5041	0x5041		/* 88SX5041 SATA */
#define USB_DEVICE_MARVELL_88SX5080	0x5080		/* 88SX5080 SATA */
#define USB_DEVICE_MARVELL_88SX5081	0x5081		/* 88SX5081 SATA */
#define USB_DEVICE_MARVELL_88F5082	0x5082		/* 88F5082 SoC Orion1 */
#define USB_DEVICE_MARVELL_88F5180N	0x5180		/* 88F5180N SoC Orion1 */
#define USB_DEVICE_MARVELL_88F5181	0x5181		/* 88F5181 SoC Orion1 */
#define USB_DEVICE_MARVELL_88F5182	0x5182		/* 88F5182 SoC Orion1 */
#define USB_DEVICE_MARVELL_88F5281	0x5281		/* 88F5281 SoC Orion2 */
#define USB_DEVICE_MARVELL_88SX6040	0x6040		/* 88SX6040 SATA II */
#define USB_DEVICE_MARVELL_88SX6041	0x6041		/* 88SX6041 SATA II */
#define USB_DEVICE_MARVELL_88SX6042	0x6042		/* 88SX6042 SATA IIe */
#define USB_DEVICE_MARVELL_88SX6080	0x6080		/* 88SX6080 SATA II */
#define USB_DEVICE_MARVELL_88SX6081	0x6081		/* 88SX6081 SATA II */
#define USB_DEVICE_MARVELL_88F6082	0x6082		/* 88F6082 SoC Orion1 */
#define USB_DEVICE_MARVELL_88SE6101	0x6101		/* 88SE6101 Single Port PATA133 Controller */
#define USB_DEVICE_MARVELL_88SE6121	0x6121		/* 88SE6121 SATA II Controller */
#define USB_DEVICE_MARVELL_88SE614X	0x6141		/* 88SE614X SATA II USB-E Controller */
#define USB_DEVICE_MARVELL_88SE6145	0x6145		/* 88SE6145 SATA II USB-E Controller */
#define USB_DEVICE_MARVELL_88F6180	0x6180		/* 88F6180 SoC Kirkwood */
#define USB_DEVICE_MARVELL_88F6183	0x6183		/* 88F6183 SoC Orion1 */
#define USB_DEVICE_MARVELL_88F6192	0x6192		/* 88F6192 SoC Kirkwood */
#define USB_DEVICE_MARVELL_88F6281	0x6281		/* 88F6281 SoC Kirkwood */
#define USB_DEVICE_MARVELL_88F6282	0x6282		/* 88F6282 SoC Kirkwood */
#define USB_DEVICE_MARVELL_GT64130	0x6320		/* GT-64130 System Controller */
#define USB_DEVICE_MARVELL_GT64260	0x6430		/* GT-64260 System Controller */
#define USB_DEVICE_MARVELL_MV64360	0x6460		/* MV6436x System Controller */
#define USB_DEVICE_MARVELL_MV64460	0x6480		/* MV6446x System Controller */
#define USB_DEVICE_MARVELL_MV6707	0x6707		/* MV6707 SoC Armada 370 */
#define USB_DEVICE_MARVELL_MV6710	0x6710		/* MV6710 SoC Armada 370 */
#define USB_DEVICE_MARVELL_MV6W11	0x6711		/* MV6W11 SoC Armada 370 */
#define USB_DEVICE_MARVELL_88SX7042	0x7042		/* 88SX7042 SATA IIe */
#define USB_DEVICE_MARVELL_MV78100	0x7810		/* MV78100 SoC Discovery Innovation */
#define USB_DEVICE_MARVELL_MV78130	0x7813		/* MV78130 SoC Armada XP */
#define USB_DEVICE_MARVELL_MV78160	0x7816		/* MV78160 SoC Armada XP */
#define USB_DEVICE_MARVELL_MV78200	0x7820		/* MV78200 SoC Discovery Innovation */
#define USB_DEVICE_MARVELL_MV78230	0x7823		/* MV78230 SoC Armada XP */
#define USB_DEVICE_MARVELL_MV78260	0x7826		/* MV78260 SoC Armada XP */
#define USB_DEVICE_MARVELL_MV78460	0x7846		/* MV78460 SoC Armada XP */
#define USB_DEVICE_MARVELL_88W8660	0x8660		/* 88W8660 SoC Orion1 */

#define USB_DEVICE_MARVELL2_88SE9120	0x9120		/* 88SE9120 SATA */
#define USB_DEVICE_MARVELL2_88SE912X	0x9123		/* 88SE912[38] SATA II or III USB-E AHCI Controller */
#define USB_DEVICE_MARVELL2_88SE9125	0x9125		/* 88SE9125 SATA III USB-E AHCI Controller */
#define USB_DEVICE_MARVELL2_88SE9172	0x9172		/* 88SE9172 SATA */
#define USB_DEVICE_MARVELL2_88SE9182	0x9182		/* 88SE9182 SATA */
#define USB_DEVICE_MARVELL2_88SE9183	0x9183		/* 88SE9183 SATA */
#define USB_DEVICE_MARVELL2_88SE91XX	0x91a3		/* 88SE91XX SATA */
#define USB_DEVICE_MARVELL2_88SE9215	0x9215		/* 88SE9215 SATA */
#define USB_DEVICE_MARVELL2_88SE9220	0x9220		/* 88SE9220 SATA */
#define USB_DEVICE_MARVELL2_88SE9230	0x9230		/* 88SE9230 SATA */
#define USB_DEVICE_MARVELL2_88SE9235	0x9235		/* 88SE9235 SATA */

/* Global Sun Tech products */
#define USB_DEVICE_GLOBALSUN_GL24110P	0x1101		/* GL24110P USB IEEE 802.11b */
#define USB_DEVICE_GLOBALSUN_GL24110P02	0x1102		/* GL24110P USB IEEE 802.11b */

/* Guillemot products */
#define USB_DEVICE_GUILLEMOT_MAXIRADIO	0x1001		/* MAXIRADIO */

/* Hawking products */
#define USB_DEVICE_HAWKING_PN672TX	0xab08		/* PN672TX 10/100 Ethernet */

/* Heuricon products */
#define USB_DEVICE_HEURICON_PMPPC	0x000e		/* PM/PPC */

/* Hewlett-Packard products */
#define USB_DEVICE_HP_VISUALIZE_EG	0x1005		/* A4977A Visualize EG */
#define USB_DEVICE_HP_VISUALIZE_FX6	0x1006		/* Visualize FX6 */
#define USB_DEVICE_HP_VISUALIZE_FX4	0x1008		/* Visualize FX4 */
#define USB_DEVICE_HP_VISUALIZE_FX2	0x100a		/* Visualize FX2 */
#define USB_DEVICE_HP_TACHYON_TL	0x1028		/* Tachyon TL FC Controller */
#define USB_DEVICE_HP_TACHYON_XL2	0x1029		/* Tachyon XL2 FC Controller */
#define USB_DEVICE_HP_TACHYON_TS	0x102A		/* Tachyon TS FC Controller */
#define USB_DEVICE_HP_J2585A	0x1030		/* J2585A */
#define USB_DEVICE_HP_J2585B	0x1031		/* J2585B */
#define USB_DEVICE_HP_DIVA	0x1048		/* Diva Serial Multiport */
#define USB_DEVICE_HP_ELROY	0x1054		/* Elroy Ropes-USB */
#define USB_DEVICE_HP_VISUALIZE_FXE	0x108b		/* Visualize FXe */
#define USB_DEVICE_HP_TOPTOOLS	0x10c1		/* TopTools Communications Port */
#define USB_DEVICE_HP_NETRAID_4M	0x10c2		/* NetRaid-4M */
#define USB_DEVICE_HP_SMARTIRQ	0x10ed		/* NetServer SmartIRQ */
#define USB_DEVICE_HP_82557B	0x1200		/* 82557B 10/100 NIC */
#define USB_DEVICE_HP_PLUTO	0x1229		/* Pluto MIO */
#define USB_DEVICE_HP_ZX1_IOC	0x122a		/* zx1 IOC */
#define USB_DEVICE_HP_MERCURY	0x122e		/* Mercury Ropes-USB */
#define USB_DEVICE_HP_QUICKSILVER	0x12b4		/* QuickSilver Ropes-USB */

#define USB_DEVICE_HP_HPSAV100	0x3210		/* Smart Array V100 */
#define USB_DEVICE_HP_HPSAE200I_1	0x3211		/* Smart Array E200i */
#define USB_DEVICE_HP_HPSAE200	0x3212		/* Smart Array E200 */
#define USB_DEVICE_HP_HPSAE200I_2	0x3213		/* Smart Array E200i */
#define USB_DEVICE_HP_HPSAE200I_3	0x3214		/* Smart Array E200i */
#define USB_DEVICE_HP_HPSAE200I_4	0x3215		/* Smart Array E200i */
#define USB_DEVICE_HP_HPSA_1	0x3220		/* Smart Array */
#define USB_DEVICE_HP_HPSA_2	0x3222		/* Smart Array */
#define USB_DEVICE_HP_HPSAP800	0x3223		/* Smart Array P600 */
#define USB_DEVICE_HP_HPSAP600	0x3225		/* Smart Array P600 */
#define USB_DEVICE_HP_HPSA_3	0x3230		/* Smart Array */
#define USB_DEVICE_HP_HPSA_4	0x3231		/* Smart Array */
#define USB_DEVICE_HP_HPSA_5	0x3232		/* Smart Array */
#define USB_DEVICE_HP_HPSA_6	0x3233		/* Smart Array */
#define USB_DEVICE_HP_HPSAP400	0x3234		/* Smart Array P400 */
#define USB_DEVICE_HP_HPSAP400I	0x3235		/* Smart Array P400i */
#define USB_DEVICE_HP_HPSA_7	0x3236		/* Smart Array */
#define USB_DEVICE_HP_HPSA_8	0x3237		/* Smart Array */
#define USB_DEVICE_HP_HPSA_9	0x3238		/* Smart Array */
#define USB_DEVICE_HP_HPSA_10	0x3239		/* Smart Array */
#define USB_DEVICE_HP_HPSA_11	0x323a		/* Smart Array */
#define USB_DEVICE_HP_HPSA_12	0x323b		/* Smart Array */
#define USB_DEVICE_HP_HPSA_13	0x323c		/* Smart Array */
#define USB_DEVICE_HP_USB	0x3300		/* iLO3 Virtual USB */
#define USB_DEVICE_HP_ILO3_SLAVE	0x3306		/* iLO3 Slave */
#define USB_DEVICE_HP_ILO3_MGMT	0x3307		/* iLO3 Management */
#define USB_DEVICE_HP_RS780_PPB_GFX	0x9602		/* (AMD) RS780 USB-USB Bridge (int gfx) */

/* Hifn products */
#define USB_DEVICE_HIFN_7751	0x0005		/* 7751 */
#define USB_DEVICE_HIFN_6500	0x0006		/* 6500 */
#define USB_DEVICE_HIFN_7811	0x0007		/* 7811 */
#define USB_DEVICE_HIFN_7951	0x0012		/* 7951 */
#define USB_DEVICE_HIFN_7955	0x0020		/* 7954/7955 */
#define USB_DEVICE_HIFN_7956	0x001d		/* 7956 */
#define USB_DEVICE_HIFN_78XX	0x0014		/* 7814/7851/7854 */
#define USB_DEVICE_HIFN_8065	0x0016		/* 8065 */
#define USB_DEVICE_HIFN_8165	0x0017		/* 8165 */
#define USB_DEVICE_HIFN_8154	0x0018		/* 8154 */

/* HiNT products */
#define USB_DEVICE_HINT_HB1	0x0021		/* HB1 USB-USB Bridge */
#define USB_DEVICE_HINT_HB4	0x0022		/* HB4 USB-USB Bridge */

/* Hitachi products */
#define USB_DEVICE_HITACHI_SWC	0x0101		/* MSVCC01/02/03/04 Video Capture Cards */
#define USB_DEVICE_HITACHI_SH7751	0x3505		/* SH7751 USB Controller */
#define USB_DEVICE_HITACHI_SH7751R	0x350e		/* SH7751R USB Controller */

/* IBM products */
#define USB_DEVICE_IBM_MCABRIDGE	0x0002		/* MCA Bridge */
#define USB_DEVICE_IBM_ALTALITE	0x0005		/* CPU Bridge - Alta Lite */
#define USB_DEVICE_IBM_ALTAMP	0x0007		/* CPU Bridge - Alta MP */
#define USB_DEVICE_IBM_ISABRIDGE	0x000a		/* Fire Coral ISA Bridge w/ PnP */
#define USB_DEVICE_IBM_POWERWAVE	0x0013		/* PowerWave Graphics Adapter */
#define USB_DEVICE_IBM_IDAHO	0x0015		/* Idaho USB Bridge */
#define USB_DEVICE_IBM_CPUBRIDGE	0x0017		/* CPU Bridge */
#define USB_DEVICE_IBM_LANSTREAMER	0x0018		/* Auto LANStreamer */
#define USB_DEVICE_IBM_GXT150P	0x001b		/* GXT-150P 2D Accelerator */
#define USB_DEVICE_IBM_CARRERA	0x001c		/* Carrera USB Bridge */
#define USB_DEVICE_IBM_82G2675	0x001d		/* 82G2675 SCSI-2 Fast Controller */
#define USB_DEVICE_IBM_MCABRIDGE2	0x0020		/* MCA Bridge */
#define USB_DEVICE_IBM_82351	0x0022		/* 82351 USB-USB Bridge */
#define USB_DEVICE_IBM_MONNAV	0x002c		/* Montana/Nevada USB Bridge and Memory Controller */
#define USB_DEVICE_IBM_PYTHON	0x002d		/* Python USB-USB Bridge */
#define USB_DEVICE_IBM_SERVERAID	0x002e		/* ServeRAID (copperhead) */
#define USB_DEVICE_IBM_GXT250P	0x003c		/* GXT-250P Graphics Adapter */
#define USB_DEVICE_IBM_OLYMPIC	0x003e		/* 16/4 Token Ring */
#define USB_DEVICE_IBM_MIAMI	0x0036		/* Miami/USB */
#define USB_DEVICE_IBM_82660	0x0037		/* 82660 PowerPC to USB Bridge and Memory Controller */
#define USB_DEVICE_IBM_MPIC	0x0046		/* MPIC */
#define USB_DEVICE_IBM_TURBOWAYS25	0x0053		/* Turboways 25 ATM */
#define USB_DEVICE_IBM_GXT500P	0x0054		/* GXT-500P/GXT550P Graphics Adapter */
#define USB_DEVICE_IBM_I82557B	0x005c		/* i82557B 10/100 Ethernet */
#define USB_DEVICE_IBM_GXT800P	0x005e		/* GXT-800P Graphics Adapter */
#define USB_DEVICE_IBM_EADSUSB	0x008b		/* EADS USB-USB Bridge */
#define USB_DEVICE_IBM_GXT3000P	0x008e		/* GXT-3000P Graphics Adapter */
#define USB_DEVICE_IBM_GXT3000P2	0x0090		/* GXT-3000P Graphics Adapter(2) */
#define USB_DEVICE_IBM_GXT2000P	0x00b8		/* GXT-2000P Graphics Adapter */
#define USB_DEVICE_IBM_OLYMPIC2	0x00ce		/* Olympic 2 Token Ring */
#define USB_DEVICE_IBM_CPC71064	0x00fc		/* CPC710 Dual Bridge and Memory Controller (USB64) */
#define USB_DEVICE_IBM_CPC71032	0x0105		/* CPC710 Dual Bridge and Memory Controller (USB32) */
#define USB_DEVICE_IBM_TPAUDIO	0x0153		/* ThinkPad 600X/A20/T20/T22 Audio */
#define USB_DEVICE_IBM_405GP	0x0156		/* PPC 405GP USB Bridge */
#define USB_DEVICE_IBM_GXT4000P	0x016e		/* GXT-4000P Graphics Adapter */
#define USB_DEVICE_IBM_GXT6000P	0x0170		/* GXT-6000P Graphics Adapter */
#define USB_DEVICE_IBM_GXT300P	0x017d		/* GXT-300P Graphics Adapter */
#define USB_DEVICE_IBM_133USBX	0x01a7		/* 133 USB-X Bridge */
#define USB_DEVICE_IBM_SERVERAID4	0x01bd		/* ServeRAID 4/5 (morpheus) */
#define USB_DEVICE_IBM_440GP	0x01ef		/* PPC 440GP USB Bridge */
#define USB_DEVICE_IBM_IBMETHER	0x01ff		/* 10/100 Ethernet */
#define USB_DEVICE_IBM_GXT6500P	0x021b		/* GXT-6500P Graphics Adapter */
#define USB_DEVICE_IBM_GXT4500P	0x021c		/* GXT-4500P Graphics Adapter */
#define USB_DEVICE_IBM_GXT135P	0x0233		/* GXT-135P Graphics Adapter */
#define USB_DEVICE_IBM_4810_BSP	0x0295		/* 4810 BSP */
#define USB_DEVICE_IBM_4810_SCC	0x0297		/* 4810 SCC */
#define USB_DEVICE_IBM_SERVERAID8K	0x9580		/* ServeRAID 8k */
#define USB_DEVICE_IBM_MPIC2	0xffff		/* MPIC-II */

/* IC Ensemble / VIA Technologies products */
#define USB_DEVICE_ICENSEMBLE_ICE1712	0x1712		/* Envy24 Multichannel Audio Controller */
#define USB_DEVICE_ICENSEMBLE_VT1720	0x1724		/* Envy24PT/HT Multi-Channel Audio Controller */

/* Conexant (iCompression, GlobeSpan) products */
#define USB_DEVICE_ICOMPRESSION_ITVC15	0x0803		/* iTVC15 MPEG2 Codec */

/* IDT products */
#define USB_DEVICE_IDT_77201	0x0001		/* 77201/77211 ATM (\"NICStAR\") */
#define USB_DEVICE_IDT_RC32334	0x0204		/* RC32334 System Controller */
#define USB_DEVICE_IDT_RC32332	0x0205		/* RC32332 System Controller */

/* Industrial Computer Source */
#define USB_DEVICE_INDCOMPSRC_WDT50x	0x22c0		/* USB-WDT50x Watchdog Timer */

/* Initio products */
#define USB_DEVICE_INITIO_1622	0x1622		/* INIC-1622 SATA */
#define USB_DEVICE_INITIO_I920	0x0002		/* INIC-920 SCSI */
#define USB_DEVICE_INITIO_I850	0x0850		/* INIC-850 SCSI */
#define USB_DEVICE_INITIO_I1060	0x1060		/* INIC-1060 SCSI */
#define USB_DEVICE_INITIO_I940	0x9400		/* INIC-940 SCSI */
#define USB_DEVICE_INITIO_I935	0x9401		/* INIC-935 SCSI */
#define USB_DEVICE_INITIO_I950	0x9500		/* INIC-950 SCSI */

/* Integraphics Systems products */
#define USB_DEVICE_INTEGRAPHICS_IGA1680	0x1680		/* IGA 1680 */
#define USB_DEVICE_INTEGRAPHICS_IGA1682	0x1682		/* IGA 1682 */
#define USB_DEVICE_INTEGRAPHICS_CYBERPRO2000	0x2000		/* CyberPro 2000 */
#define USB_DEVICE_INTEGRAPHICS_CYBERPRO2010	0x2010		/* CyberPro 2010 */

/* Integrated Micro Solutions products */
#define USB_DEVICE_IMS_8849	0x8849		/* 8849 */
#define USB_DEVICE_IMS_TT128M	0x9128		/* TwinTurbo 128M */

/* Intel products */
#define USB_DEVICE_INTEL_IRONLAKE_D_HB	0x0040		/* Iron Lake Host Bridge */
#define USB_DEVICE_INTEL_IRONLAKE_D_IGD	0x0042		/* Iron Lake Integrated Graphics Device */
#define USB_DEVICE_INTEL_IRONLAKE_M_HB	0x0044		/* Iron Lake Host Bridge */
#define USB_DEVICE_INTEL_IRONLAKE_M_IGD	0x0046		/* Iron Lake Integrated Graphics Device */
#define USB_DEVICE_INTEL_IRONLAKE_MA_HB	0x0062		/* Iron Lake Host Bridge */
#define USB_DEVICE_INTEL_IRONLAKE_MC2_HB	0x006a		/* Iron Lake Host Bridge */
#define USB_DEVICE_INTEL_WIFI_LINK_6005_2X2_1	0x0082		/* Centrino Advanced-N 6205 */
#define USB_DEVICE_INTEL_WIFI_LINK_1000_1	0x0083		/* WiFi Link 1000 */
#define USB_DEVICE_INTEL_WIFI_LINK_1000_2	0x0084		/* WiFi Link 1000 */
#define USB_DEVICE_INTEL_WIFI_LINK_6005_2X2_2	0x0085		/* Centrino Advanced-N 6205 */
#define USB_DEVICE_INTEL_WIFI_LINK_6050_2X2_1	0x0087		/* Centrino Advanced-N 6250 */
#define USB_DEVICE_INTEL_WIFI_LINK_6050_2X2_2	0x0089		/* Centrino Advanced-N 6250 */
#define USB_DEVICE_INTEL_WIFI_LINK_1030_1	0x008a		/* Centrino Wireless-N 1030 */
#define USB_DEVICE_INTEL_WIFI_LINK_1030_2	0x008b		/* Centrino Wireless-N 1030 */
#define USB_DEVICE_INTEL_WIFI_LINK_6230_1	0x0090		/* Centrino Advanced-N 6230 */
#define USB_DEVICE_INTEL_WIFI_LINK_6230_2	0x0091		/* Centrino Advanced-N 6230 */
#define USB_DEVICE_INTEL_SANDYBRIDGE_HB	0x0100		/* Sandy Bridge Host Bridge */
#define USB_DEVICE_INTEL_SANDYBRIDGE_USBE	0x0101		/* Sandy Bridge USBe Root port */
#define USB_DEVICE_INTEL_SANDYBRIDGE_IGD	0x0102		/* Sandy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_SANDYBRIDGE_USBE_1	0x0105		/* Sandy Bridge USBe Root port */
#define USB_DEVICE_INTEL_SANDYBRIDGE_USBE_2	0x0109		/* Sandy Bridge USBe Root port */
#define USB_DEVICE_INTEL_SANDYBRIDGE_IGD_1	0x0112		/* Sandy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_SANDYBRIDGE_IGD_2	0x0122		/* Sandy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_SANDYBRIDGE_M_HB	0x0104		/* Sandy Bridge Host Bridge */
#define USB_DEVICE_INTEL_SANDYBRIDGE_M_IGD	0x0106		/* Sandy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_SANDYBRIDGE_M_IGD_1	0x0116		/* Sandy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_SANDYBRIDGE_M_IGD_2	0x0126		/* Sandy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_SANDYBRIDGE_S_HB	0x0108		/* Sandy Bridge Host Bridge */
#define USB_DEVICE_INTEL_SANDYBRIDGE_S_IGD	0x010A		/* Sandy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_IVYBRIDGE_HB	0x0150		/* Ivy Bridge Host Bridge */
#define USB_DEVICE_INTEL_IVYBRIDGE_USBE	0x0151		/* Ivy Bridge USB Express Root Port */
#define USB_DEVICE_INTEL_IVYBRIDGE_IGD	0x0152		/* Ivy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_IVYBRIDGE_M_HB	0x0154		/* Ivy Bridge Host Bridge */
#define USB_DEVICE_INTEL_IVYBRIDGE_USBE_1	0x0155		/* Ivy Bridge USB Express Root Port */
#define USB_DEVICE_INTEL_IVYBRIDGE_M_IGD	0x0156		/* Ivy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_IVYBRIDGE_S_HB	0x0158		/* Ivy Bridge Host Bridge */
#define USB_DEVICE_INTEL_IVYBRIDGE_USBE_2	0x0159		/* Ivy Bridge USB Express Root Port */
#define USB_DEVICE_INTEL_IVYBRIDGE_S_IGD	0x015a		/* Ivy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_IVYBRIDGE_USBE_3	0x015d		/* Ivy Bridge USB Express Root Port */
#define USB_DEVICE_INTEL_IVYBRIDGE_IGD_1	0x0162		/* Ivy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_IVYBRIDGE_M_IGD_1	0x0166		/* Ivy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_IVYBRIDGE_S_IGD_1	0x016a		/* Ivy Bridge Integrated Graphics Device */
#define USB_DEVICE_INTEL_80312	0x030d		/* 80312 I/O Companion Chip */
#define USB_DEVICE_INTEL_80321	0x0319		/* 80321 I/O Processor */
#define USB_DEVICE_INTEL_6700PXH_IOXAPIC	0x0326		/* 6700PXH IOxAPIC */
#define USB_DEVICE_INTEL_6700PXH_USBE0	0x0329		/* 6700PXH USB Express-to-USB Bridge #0 */
#define USB_DEVICE_INTEL_6700PXH_USBE1	0x032a		/* 6700PXH USB Express-to-USB Bridge #1 */
#define USB_DEVICE_INTEL_6702PXH_USBX	0x032c		/* 6702PXH USB Express-to-USBX */
#define USB_DEVICE_INTEL_80331	0x0335		/* Lindsay I/O Processor USB-X Bridge */
#define USB_DEVICE_INTEL_41210A	0x0340		/* Serial to Parallel USB Bridge A */
#define USB_DEVICE_INTEL_41210B	0x0341		/* Serial to Parallel USB Bridge B */
#define USB_DEVICE_INTEL_IOP333_A	0x0370		/* IOP333 USB Express-to-USB Bridge #0 */
#define USB_DEVICE_INTEL_IOP333_B	0x0372		/* IOP333 USB Express-to-USB Bridge #1 */
#define USB_DEVICE_INTEL_SRCZCRX	0x0407		/* RAID Controller */
#define USB_DEVICE_INTEL_SRCU42E	0x0408		/* SCSI RAID Controller */
#define USB_DEVICE_INTEL_SRCS28X	0x0409		/* SATA RAID Controller */
#define USB_DEVICE_INTEL_HASWELL_IGD	0x0402		/* Haswell Integrated Graphics Device */
#define USB_DEVICE_INTEL_HASWELL_IGD_1	0x0412		/* Haswell Integrated Graphics Device */
#define USB_DEVICE_INTEL_DH89XX_QA	0x0434		/* DH89xx QuiskAssit */
#define USB_DEVICE_INTEL_DH89XXCC_SGMII	0x0438		/* DH89XXCC SGMII */
#define USB_DEVICE_INTEL_DH89XXCC_SERDES	0x043a		/* DH89XXCC SerDes */
#define USB_DEVICE_INTEL_DH89XXCC_BPLANE	0x043c		/* DH89XXCC backplane */
#define USB_DEVICE_INTEL_DH89XXCC_SFP	0x0440		/* DH89XXCC SFP */
#define USB_DEVICE_INTEL_PCEB	0x0482		/* 82375EB/SB USB-EISA Bridge */
#define USB_DEVICE_INTEL_CDC	0x0483		/* 82424ZX Cache and DRAM Controller */
#define USB_DEVICE_INTEL_SIO	0x0484		/* 82378ZB System I/O */
#define USB_DEVICE_INTEL_82426EX	0x0486		/* 82426EX USB-ISA Bridge */
#define USB_DEVICE_INTEL_PCMC	0x04a3		/* 82434LX/NX USB, Cache and Memory Controller (PCMC) */
#define USB_DEVICE_INTEL_GDT_RAID1	0x0600		/* GDT RAID */
#define USB_DEVICE_INTEL_GDT_RAID2	0x061f		/* GDT RAID */
#define USB_DEVICE_INTEL_WIFI_LINK_6150_1	0x0885		/* Centrino Wireless-N 6150 */
#define USB_DEVICE_INTEL_WIFI_LINK_6150_2	0x0886		/* Centrino Wireless-N 6150 */
#define USB_DEVICE_INTEL_WIFI_LINK_2230_1	0x0887		/* Centrino Wireless-N 2230 */
#define USB_DEVICE_INTEL_WIFI_LINK_2230_2	0x0888		/* Centrino Wireless-N 2230 */
#define USB_DEVICE_INTEL_WIFI_LINK_6235	0x088e		/* Centrino Advanced-N 6235 */
#define USB_DEVICE_INTEL_WIFI_LINK_6235_2	0x088f		/* Centrino Advanced-N 6235 */
#define USB_DEVICE_INTEL_WIFI_LINK_2200_1	0x0890		/* Centrino Wireless-N 2200 */
#define USB_DEVICE_INTEL_WIFI_LINK_2200_2	0x0891		/* Centrino Wireless-N 2200 */
#define USB_DEVICE_INTEL_WIFI_LINK_135_1	0x0892		/* Centrino Wireless-N 135 */
#define USB_DEVICE_INTEL_WIFI_LINK_135_2	0x0893		/* Centrino Wireless-N 135 */
#define USB_DEVICE_INTEL_WIFI_LINK_105_1	0x0894		/* Centrino Wireless-N 105 */
#define USB_DEVICE_INTEL_WIFI_LINK_105_2	0x0895		/* Centrino Wireless-N 105 */
#define USB_DEVICE_INTEL_WIFI_LINK_130_1	0x0896		/* Centrino Wireless-N 130 */
#define USB_DEVICE_INTEL_WIFI_LINK_130_2	0x0897		/* Centrino Wireless-N 130 */
#define USB_DEVICE_INTEL_X1000_SDIO_EMMC	0x08a7		/* Quark X1000 SDIO/eMMC */
#define USB_DEVICE_INTEL_WIFI_LINK_100_1	0x08ae		/* Centrino Wireless-N 100 */
#define USB_DEVICE_INTEL_WIFI_LINK_100_2	0x08af		/* Centrino Wireless-N 100 */
#define USB_DEVICE_INTEL_WIFI_LINK_7260_1	0x08b1		/* Dual Band Wireless AC 7260 */
#define USB_DEVICE_INTEL_WIFI_LINK_7260_2	0x08b2		/* Dual Band Wireless AC 7260 */
#define USB_DEVICE_INTEL_WIFI_LINK_3160_1	0x08b3		/* Dual Band Wireless AC 3160 */
#define USB_DEVICE_INTEL_WIFI_LINK_3160_2	0x08b4		/* Dual Band Wirelsss AC 3160 */
#define USB_DEVICE_INTEL_X1000_I2C_GPIO	0x0934		/* Quark X1000 I2C and GPIO */
#define USB_DEVICE_INTEL_X1000_SPI	0x0935		/* Quark X1000 SPI */
#define USB_DEVICE_INTEL_X1000_HS_UART	0x0936		/* Quark X1000 HS-UART */
#define USB_DEVICE_INTEL_X1000_MAC	0x0937		/* Quark X1000 10/100 Ethernet MAC */
#define USB_DEVICE_INTEL_X1000_EHCI	0x0939		/* Quark X1000 EHCI */
#define USB_DEVICE_INTEL_X1000_OHCI	0x093a		/* Quark X1000 OHCI */
#define USB_DEVICE_INTEL_X1000_HB	0x0958		/* Quark X1000 Host Bridge */
#define USB_DEVICE_INTEL_WIFI_LINK_7265_1	0x095a		/* Dual Band Wireless AC 7265 */
#define USB_DEVICE_INTEL_WIFI_LINK_7265_2	0x095b		/* Dual Band Wireless AC 7265 */
#define USB_DEVICE_INTEL_X1000_LB	0x095e		/* Quark X1000 Legacy Bridge */
#define USB_DEVICE_INTEL_80960RM	0x0962		/* i960 RM USB-USB */
#define USB_DEVICE_INTEL_80960RN	0x0964		/* i960 RN USB-USB */
#define USB_DEVICE_INTEL_CORE4G_D_ULT_GT1	0x0a02		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_M_HOST_DRAM	0x0a04		/* Core 4G (mobile) Host Bridge, DRAM */
#define USB_DEVICE_INTEL_CORE4G_M_ULT_GT1	0x0a06		/* HD Graphics (GT1) */
#define USB_DEVICE_INTEL_CORE4G_S_ULT_GT1	0x0a0a		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_R_ULT_GT1_1	0x0a0b		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_M_MINI_HDA	0x0a0c		/* Core 4G (mobile) Mini HD audio */
#define USB_DEVICE_INTEL_CORE4G_R_ULT_GT1_2	0x0a0e		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_D_ULT_GT2	0x0a12		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_M_ULT_GT2	0x0a16		/* HD Graphics (GT2) */
#define USB_DEVICE_INTEL_CORE4G_S_ULT_GT2	0x0a1a		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_R_ULT_GT2_1	0x0a1b		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_R_ULT_GT2_2	0x0a1e		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_D_ULT_GT3	0x0a22		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_M_ULT_GT3	0x0a26		/* HD Graphics 5000 (GT3) */
#define USB_DEVICE_INTEL_CORE4G_S_ULT_GT3	0x0a2a		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_R_ULT_GT3_1	0x0a2b		/* HD Graphics */
#define USB_DEVICE_INTEL_CORE4G_R_ULT_GT3_2	0x0a2e		/* Iris Graphics 5100 */
#define USB_DEVICE_INTEL_HASWELL_HOST_DRAM	0x0c00		/* Haswell Host Bridge, DRAM */
#define USB_DEVICE_INTEL_HASWELL_USBE16	0x0c01		/* Haswell USB-E x16 Controller */
#define USB_DEVICE_INTEL_HASWELL_USBE8	0x0c05		/* Haswell USB-E x8 Controller */
#define USB_DEVICE_INTEL_XE3_12KV3_HOST_DRAM	0x0c08		/* Xeon E3-1200 v3 Host Bridge, DRAM */
#define USB_DEVICE_INTEL_HASWELL_USBE4	0x0c09		/* Haswell USB-E x4 Controller */
#define USB_DEVICE_INTEL_HASWELL_MINI_HDA	0x0c0c		/* Haswell Mini HD Audio Controller */
#define USB_DEVICE_INTEL_S1200_USBE_1	0x0c46		/* Atom S1200 USBe Root Port 1 */
#define USB_DEVICE_INTEL_S1200_USBE_2	0x0c47		/* Atom S1200 USBe Root Port 2 */
#define USB_DEVICE_INTEL_S1200_USBE_3	0x0c48		/* Atom S1200 USBe Root Port 3 */
#define USB_DEVICE_INTEL_S1200_USBE_4	0x0c49		/* Atom S1200 USBe Root Port 4 */
#define USB_DEVICE_INTEL_S1200_INTERNALMNG	0x0c54		/* Atom S1200 Internal management */
#define USB_DEVICE_INTEL_S1200_DFX1	0x0c55		/* Atom S1200 Debug function 1 */
#define USB_DEVICE_INTEL_S1200_DFX2	0x0c56		/* Atom S1200 Debug function 2 */
#define USB_DEVICE_INTEL_S1200_SMBUS_0	0x0c59		/* Atom S1200 SMBus 0 (USBe mass-storage) */
#define USB_DEVICE_INTEL_S1200_SMBUS_1	0x0c5a		/* Atom S1200 SMBus 1 (enclosure maintain) */
#define USB_DEVICE_INTEL_S1200_SMBUS_2	0x0c5b		/* Atom S1200 SMBus 2 */
#define USB_DEVICE_INTEL_S1200_SMBUS_3	0x0c5c		/* Atom S1200 SMBus 3 */
#define USB_DEVICE_INTEL_S1200_SMBUS_4	0x0c5d		/* Atom S1200 SMBus 4 */
#define USB_DEVICE_INTEL_S1200_SMBUS_5	0x0c5e		/* Atom S1200 SMBus 5 */
#define USB_DEVICE_INTEL_S1200_UART	0x0c5f		/* Atom S1200 High-Speed UART */
#define USB_DEVICE_INTEL_S1200_ILB	0x0c60		/* Atom S1200 LPC bridge */
#define USB_DEVICE_INTEL_S1200_S1220	0x0c72		/* Atom S1220 Internal */
#define USB_DEVICE_INTEL_S1200_S1240	0x0c73		/* Atom S1240 Internal */
#define USB_DEVICE_INTEL_S1200_S1260	0x0c75		/* Atom S1260 Internal */
#define USB_DEVICE_INTEL_BAYTRAIL_HB	0x0f00		/* Bay Trail Processor Transaction Router */
#define USB_DEVICE_INTEL_BAYTRAIL_HDA	0x0f04		/* Bay Trail HD Audio */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO2_DMA	0x0f06		/* Bay Trail Serial IO (DMA) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO2_PWM1	0x0f08		/* Bay Trail Serial IO (PWM) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO2_PWM2	0x0f09		/* Bay Trail Serial IO (PWM) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO2_UART1	0x0f0a		/* Bay Trail Serial IO (HSUART) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO2_UART2	0x0f0c		/* Bay Trail Serial IO (HSUART) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO2_SPI	0x0f0e		/* Bay Trail Serial IO (SPI) */
#define USB_DEVICE_INTEL_BAYTRAIL_PCU_SMB	0x0f12		/* Bay Trail PCU SMBus */
#define USB_DEVICE_INTEL_BAYTRAIL_SCC_MMC	0x0f14		/* Bay Trail Storage Control Cluster(MMC) */
#define USB_DEVICE_INTEL_BAYTRAIL_SCC_SDIO	0x0f15		/* Bay Trail Storage Control Cluster(SDIO) */
#define USB_DEVICE_INTEL_BAYTRAIL_SCC	0x0f16		/* Bay Trail Storage Control Cluster(SD) */
#define USB_DEVICE_INTEL_BAYTRAIL_TXE	0x0f18		/* Bay Trail Trusted Execution Engine */
#define USB_DEVICE_INTEL_BAYTRAIL_PCU_LPC	0x0f1c		/* Bay Trail LPC Interface Bridge */
#define USB_DEVICE_INTEL_BAYTRAIL_SATA_IDE_0	0x0f20		/* Bay Trail SATA (IDE) */
#define USB_DEVICE_INTEL_BAYTRAIL_SATA_IDE_1	0x0f21		/* Bay Trail SATA (IDE) */
#define USB_DEVICE_INTEL_BAYTRAIL_SATA_AHCI_0	0x0f22		/* Bay Trail SATA (AHCI) */
#define USB_DEVICE_INTEL_BAYTRAIL_SATA_AHCI_1	0x0f23		/* Bay Trail SATA (AHCI) */
#define USB_DEVICE_INTEL_BAYTRAIL_LPEA	0x0f28		/* Bay Trail Low Power Engine Audio */
#define USB_DEVICE_INTEL_BAYTRAIL_IGD	0x0f31		/* Bay Trail Integrated Graphics Device */
#define USB_DEVICE_INTEL_BAYTRAIL_EHCI	0x0f34		/* Bay Trail USB EHCI */
#define USB_DEVICE_INTEL_BAYTRAIL_XHCI	0x0f35		/* Bay Trail USB xHCI */
#define USB_DEVICE_INTEL_BAYTRAIL_USB_DEV	0x0f37		/* Bay Trail USB device */
#define USB_DEVICE_INTEL_BAYTRAIL_CISP	0x0f38		/* Bay Trail Camera Image Signal Processor */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO_DMA	0x0f40		/* Bay Trail Serial IO (DMA) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO_I2C1	0x0f41		/* Bay Trail Serial IO (I2C) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO_I2C2	0x0f42		/* Bay Trail Serial IO (I2C) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO_I2C3	0x0f43		/* Bay Trail Serial IO (I2C) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO_I2C4	0x0f44		/* Bay Trail Serial IO (I2C) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO_I2C5	0x0f45		/* Bay Trail Serial IO (I2C) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO_I2C6	0x0f46		/* Bay Trail Serial IO (I2C) */
#define USB_DEVICE_INTEL_BAYTRAIL_SIO_I2C7	0x0f47		/* Bay Trail Serial IO (I2C) */
#define USB_DEVICE_INTEL_BAYTRAIL_USBE_1	0x0f48		/* Bay Trail USBE Root Port */
#define USB_DEVICE_INTEL_BAYTRAIL_USBE_2	0x0f4a		/* Bay Trail USBE Root Port */
#define USB_DEVICE_INTEL_BAYTRAIL_USBE_3	0x0f4c		/* Bay Trail USBE Root Port */
#define USB_DEVICE_INTEL_BAYTRAIL_USBE_4	0x0f4e		/* Bay Trail USBE Root Port */
#define USB_DEVICE_INTEL_82542	0x1000		/* i82542 Gigabit Ethernet */
#define USB_DEVICE_INTEL_82543GC_FIBER	0x1001		/* i82453GC 1000baseX Ethernet */
#define USB_DEVICE_INTEL_MODEM56	0x1002		/* 56k Modem */
#define USB_DEVICE_INTEL_82543GC_COPPER	0x1004		/* i82543GC 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82544EI_COPPER	0x1008		/* i82544EI 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82544EI_FIBER	0x1009		/* i82544EI 1000baseX Ethernet */
#define USB_DEVICE_INTEL_82544GC_COPPER	0x100c		/* i82544GC 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82544GC_LOM	0x100d		/* i82544GC (LOM) Gigabit Ethernet */
#define USB_DEVICE_INTEL_82540EM	0x100e		/* i82540EM 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82545EM_COPPER	0x100f		/* i82545EM 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82546EB_COPPER	0x1010		/* i82546EB 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82545EM_FIBER	0x1011		/* i82545EM 1000baseX Ethernet */
#define USB_DEVICE_INTEL_82546EB_FIBER	0x1012		/* i82546EB 1000baseX Ethernet */
#define USB_DEVICE_INTEL_82541EI	0x1013		/* i82541EI Gigabit Ethernet */
#define USB_DEVICE_INTEL_82541ER_LOM	0x1014		/* i82541ER (LOM) Gigabit Ethernet */
#define USB_DEVICE_INTEL_82540EM_LOM	0x1015		/* i82540EM (LOM) Gigabit Ethernet */
#define USB_DEVICE_INTEL_82540EP_LOM	0x1016		/* i82540EP (LOM) Gigabit Ethernet */
#define USB_DEVICE_INTEL_82540EP	0x1017		/* i82540EP Gigabit Ethernet */
#define USB_DEVICE_INTEL_82541EI_MOBILE	0x1018		/* i82541EI Mobile Gigabit Ethernet */
#define USB_DEVICE_INTEL_82547EI	0x1019		/* i82547EI Gigabit Ethernet */
#define USB_DEVICE_INTEL_82547EI_MOBILE	0x101a		/* i82547EI Mobile Gigabit Ethernet */
#define USB_DEVICE_INTEL_82546EB_QUAD	0x101d		/* i82546EB 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82540EP_LP	0x101e		/* i82540EP Gigabit Ethernet */
#define USB_DEVICE_INTEL_82545GM_COPPER	0x1026		/* i82545GM 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82545GM_FIBER	0x1027		/* i82545GM 1000baseX Ethernet */
#define USB_DEVICE_INTEL_82545GM_SERDES	0x1028		/* i82545GM Gigabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_PRO_100	0x1029		/* PRO/100 Ethernet */
#define USB_DEVICE_INTEL_IN_BUSINESS	0x1030		/* InBusiness Fast Ethernet LAN Controller */
#define USB_DEVICE_INTEL_PRO_100_VE_0	0x1031		/* PRO/100 VE Network Controller */
#define USB_DEVICE_INTEL_PRO_100_VE_1	0x1032		/* PRO/100 VE Network Controller */
#define USB_DEVICE_INTEL_PRO_100_VM_0	0x1033		/* PRO/100 VM Network Controller */
#define USB_DEVICE_INTEL_PRO_100_VM_1	0x1034		/* PRO/100 VM Network Controller */
#define USB_DEVICE_INTEL_82562EH_HPNA_0	0x1035		/* 82562EH HomePNA Network Controller */
#define USB_DEVICE_INTEL_82562EH_HPNA_1	0x1036		/* 82562EH HomePNA Network Controller */
#define USB_DEVICE_INTEL_82562EH_HPNA_2	0x1037		/* 82562EH HomePNA Network Controller */
#define USB_DEVICE_INTEL_PRO_100_VM_2	0x1038		/* PRO/100 VM Network Controller */
#define USB_DEVICE_INTEL_PRO_100_VE_2	0x1039		/* PRO/100 VE Network Controller w/ 82562ET/EZ PHY */
#define USB_DEVICE_INTEL_PRO_100_VE_3	0x103a		/* PRO/100 VE Network Controller w/ 82562ET/EZ (CNR) PHY */
#define USB_DEVICE_INTEL_PRO_100_VM_3	0x103b		/* PRO/100 VM Network Controller w/ 82562EM/EX PHY */
#define USB_DEVICE_INTEL_PRO_100_VM_4	0x103c		/* PRO/100 VM Network Controller w/ 82562EM/EX (CNR) PHY */
#define USB_DEVICE_INTEL_PRO_100_VE_4	0x103d		/* PRO/100 VE (MOB) Network Controller */
#define USB_DEVICE_INTEL_PRO_100_VM_5	0x103e		/* PRO/100 VM (MOB) Network Controller */
#define USB_DEVICE_INTEL_PRO_WL_2100	0x1043		/* PRO/Wireless LAN 2100 3B Mini-USB Adapter */
#define USB_DEVICE_INTEL_82597EX	0x1048		/* PRO/10GbE LR Server Adapter */
#define USB_DEVICE_INTEL_82801H_M_AMT	0x1049		/* i82801H (M_AMT) LAN Controller */
#define USB_DEVICE_INTEL_82801H_AMT	0x104a		/* i82801H (AMT) LAN Controller */
#define USB_DEVICE_INTEL_82801H_LAN	0x104b		/* i82801H LAN Controller */
#define USB_DEVICE_INTEL_82801H_IFE_LAN	0x104c		/* i82801H (IFE) LAN Controller */
#define USB_DEVICE_INTEL_82801H_M_LAN	0x104d		/* i82801H (M) LAN Controller */
#define USB_DEVICE_INTEL_PRO_100_VM_6	0x1050		/* PRO/100 VM Network Controller w/ 82562ET/EZ PHY */
#define USB_DEVICE_INTEL_82801EB_LAN	0x1051		/* 82801EB/ER 10/100 Ethernet */
#define USB_DEVICE_INTEL_PRO_100_VM_7	0x1052		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_PRO_100_VM_8	0x1053		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_PRO_100_VM_9	0x1054		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_PRO_100_VM_10	0x1055		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_PRO_100_VM_11	0x1056		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_PRO_100_VM_12	0x1057		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_PRO_100_M	0x1059		/* PRO/100 M Network Controller */
#define USB_DEVICE_INTEL_82571EB_COPPER	0x105e		/* i82571EB 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82571EB_FIBER	0x105f		/* i82571EB 1000baseX Ethernet */
#define USB_DEVICE_INTEL_82571EB_SERDES	0x1060		/* i82571EB Gigabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82801FB_LAN_2	0x1064		/* 82801FB 10/100 Ethernet */
#define USB_DEVICE_INTEL_PRO_100_VE_9	0x1065		/* PRO/100 VE Ethernet */
#define USB_DEVICE_INTEL_PRO_100_VM_13	0x1066		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_PRO_100_VM_14	0x1067		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_PRO_100_VE_5	0x1068		/* PRO/100 VE (LOM) Network Controller */
#define USB_DEVICE_INTEL_82801GB_LAN	0x1069		/* 82801GB 10/100 Ethernet */
#define USB_DEVICE_INTEL_PRO_100_VE_10	0x106a		/* PRO/100 VE Ethernet */
#define USB_DEVICE_INTEL_PRO_100_VE_11	0x106b		/* PRO/100 VE Ethernet */
#define USB_DEVICE_INTEL_82547GI	0x1075		/* i82547GI Gigabit Ethernet */
#define USB_DEVICE_INTEL_82541GI	0x1076		/* i82541GI Gigabit Ethernet */
#define USB_DEVICE_INTEL_82541GI_MOBILE	0x1077		/* i82541GI Mobile Gigabit Ethernet */
#define USB_DEVICE_INTEL_82541ER	0x1078		/* i82541ER Gigabit Ethernet */
#define USB_DEVICE_INTEL_82546GB_COPPER	0x1079		/* i82546GB 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82546GB_FIBER	0x107a		/* i82546GB 1000baseX Ethernet */
#define USB_DEVICE_INTEL_82546GB_SERDES	0x107b		/* i82546GB Gigabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82541PI	0x107c		/* i82541PI Gigabit Ethernet */
#define USB_DEVICE_INTEL_82572EI_COPPER	0x107d		/* i82572EI 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82572EI_FIBER	0x107e		/* i82572EI 1000baseX Ethernet */
#define USB_DEVICE_INTEL_82572EI_SERDES	0x107f		/* i82572EI Gigabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82546GB_USBE	0x108a		/* PRO/1000MT (82546GB) */
#define USB_DEVICE_INTEL_82573E	0x108b		/* i82573E Gigabit Ethernet */
#define USB_DEVICE_INTEL_82573E_IAMT	0x108c		/* i82573E Gigabit Ethernet */
#define USB_DEVICE_INTEL_PRO_100_VM_15	0x1091		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_PRO_100_VE_6	0x1092		/* PRO/100 VE Network Controller */
#define USB_DEVICE_INTEL_PRO_100_VE_8	0x1093		/* PRO/100 VE Network Controller */
#define USB_DEVICE_INTEL_PRO_100_VE_7	0x1094		/* PRO/100 VE Network Controller w/ 82562G PHY */
#define USB_DEVICE_INTEL_PRO_100_VM_16	0x1095		/* PRO/100 VM Network Connection */
#define USB_DEVICE_INTEL_80K3LAN_CPR_DPT	0x1096		/* i80003 Dual 1000baseT Ethernet */
#define USB_DEVICE_INTEL_80K3LAN_FIB_DPT	0x1097		/* i80003 Dual 1000baseX Ethernet */
#define USB_DEVICE_INTEL_80K3LAN_SDS_DPT	0x1098		/* i80003 Dual Gigabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82546GB_QUAD_COPPER	0x1099		/* i82546GB Quad Port Gigabit Ethernet */
#define USB_DEVICE_INTEL_82573L	0x109a		/* i82573L Gigabit Ethernet */
#define USB_DEVICE_INTEL_82571EB_QUAD_COPPER	0x10a4		/* i82571EB Quad Port Gigabit Ethernet */
#define USB_DEVICE_INTEL_82571EB_QUAD_FIBER	0x10a5		/* i82571EB Quad Port Gigabit Fiber Ethernet */
#define USB_DEVICE_INTEL_82575EB_COPPER	0x10a7		/* i82575EB dual-1000baseT Ethernet */
#define USB_DEVICE_INTEL_82575EB_FIBER_SERDES	0x10a9		/* i82575EB dual-1000baseX Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82546GB_QUAD_COPPER_KSP3	0x10b5		/* i82546GB Quad Port Gigabit Ethernet (KSP3) */
#define USB_DEVICE_INTEL_82572EI	0x10b9		/* i82572EI 1000baseT Ethernet */
#define USB_DEVICE_INTEL_80K3LAN_CPR_SPT	0x10ba		/* i80003 1000baseT Ethernet */
#define USB_DEVICE_INTEL_80K3LAN_SDS_SPT	0x10bb		/* i80003 Gigabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82571GB_QUAD_COPPER	0x10bc		/* i82571GB Quad 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82801I_IGP_AMT	0x10bd		/* 82801I (AMT) LAN Controller */
#define USB_DEVICE_INTEL_82801I_IGP_M	0x10bf		/* 82801I Mobile LAN Controller */
#define USB_DEVICE_INTEL_82801I_IFE	0x10c0		/* 82801I LAN Controller */
#define USB_DEVICE_INTEL_82801I_IFE_G	0x10c2		/* 82801I (G) LAN Controller */
#define USB_DEVICE_INTEL_82801I_IFE_GT	0x10c3		/* 82801I (GT) LAN Controller */
#define USB_DEVICE_INTEL_82801H_IFE_GT	0x10c4		/* i82801H IFE (GT) LAN Controller */
#define USB_DEVICE_INTEL_82801H_IFE_G	0x10c5		/* i82801H IFE (G) LAN Controller */
#define USB_DEVICE_INTEL_82576_COPPER	0x10c9		/* 82576 1000BaseT Ethernet */
#define USB_DEVICE_INTEL_82576_VF	0x10ca		/* 82576 1000BaseT Ethernet Virtual Function */
#define USB_DEVICE_INTEL_82801H_IGP_M_V	0x10cb		/* i82801H IGP (MV) LAN Controller */
#define USB_DEVICE_INTEL_82801J_R_BM_LM	0x10cc		/* i82567LM-2 LAN Controller */
#define USB_DEVICE_INTEL_82801J_R_BM_LF	0x10cd		/* i82567LF-2 LAN Controller */
#define USB_DEVICE_INTEL_82801J_R_BM_V	0x10ce		/* i82567V-2 LAN Controller */
#define USB_DEVICE_INTEL_82574L	0x10d3		/* i82574L 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82571PT_QUAD_COPPER	0x10d5		/* i82571PT quad-1000baseT Ethernet */
#define USB_DEVICE_INTEL_82575GB_QUAD_COPPER	0x10d6		/* i82575GB quad-1000baseT Ethernet */
#define USB_DEVICE_INTEL_82571EB_DUAL_SERDES	0x10d9		/* i82571EB dual giabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82571EB_QUAD_SERDES	0x10da		/* i82571EB qual giabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82801J_D_BM_LM	0x10de		/* i82567LM-3 LAN Controller */
#define USB_DEVICE_INTEL_82801J_D_BM_LF	0x10df		/* i82567LF-3 LAN Controller */
#define USB_DEVICE_INTEL_82575GB_QUAD_COPPER_PM	0x10e2		/* i82575GB Quad-1000baseT Ethernet (PM) */
#define USB_DEVICE_INTEL_82801I_BM	0x10e5		/* i82567LM-4 LAN Controller */
#define USB_DEVICE_INTEL_82576_FIBER	0x10e6		/* 82576 1000BaseX Ethernet */
#define USB_DEVICE_INTEL_82576_SERDES	0x10e7		/* 82576 gigabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82576_QUAD_COPPER	0x10e8		/* 82576 quad-1000BaseT Ethernet */
#define USB_DEVICE_INTEL_PCH_M_LM	0x10ea		/* PCH LAN (82577LM) Controller */
#define USB_DEVICE_INTEL_PCH_M_LC	0x10eb		/* PCH LAN (82577LC) Controller */
#define USB_DEVICE_INTEL_PCH_D_DM	0x10ef		/* PCH LAN (82578DM) Controller */
#define USB_DEVICE_INTEL_PCH_D_DC	0x10f0		/* PCH LAN (82578DC) Controller */
#define USB_DEVICE_INTEL_82801I_IGP_M_AMT	0x10f5		/* 82801I Mobile (AMT) LAN Controller */
#define USB_DEVICE_INTEL_82574LA	0x10f6		/* 82574L 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82599_KX4	0x10F7		/* 82599 (KX/KX4) 10 GbE Controller */
#define USB_DEVICE_INTEL_82599_COMBO_BACKPLANE	0x10F8		/* 82599 (combined backplane; KR/KX4/KX) 10 GbE Controller */
#define USB_DEVICE_INTEL_82599_CX4	0x10F9		/* 82599 (CX4) 10 GbE Controller */
#define USB_DEVICE_INTEL_82599_SFP	0x10FB		/* 82599 (SFI/SFP+) 10 GbE Controller */
#define USB_DEVICE_INTEL_82599_XAUI_LOM	0x10FC		/* 82599 (XAUI/BX4) 10 GbE Controller */
#define USB_DEVICE_INTEL_82552	0x10fe		/* 82552 10/100 Network Connection */
#define USB_DEVICE_INTEL_82815_DC100_HUB	0x1100		/* 82815 Hub */
#define USB_DEVICE_INTEL_82815_DC100_AGP	0x1101		/* 82815 AGP */
#define USB_DEVICE_INTEL_82815_DC100_GRAPH	0x1102		/* 82815 Graphics */
#define USB_DEVICE_INTEL_82815_NOAGP_HUB	0x1110		/* 82815 Hub */
#define USB_DEVICE_INTEL_82815_NOAGP_GRAPH	0x1112		/* 82815 Graphics */
#define USB_DEVICE_INTEL_82815_NOGRAPH_HUB	0x1120		/* 82815 Hub */
#define USB_DEVICE_INTEL_82815_NOGRAPH_AGP	0x1121		/* 82815 AGP */
#define USB_DEVICE_INTEL_82815_FULL_HUB	0x1130		/* 82815 Hub */
#define USB_DEVICE_INTEL_82815_FULL_AGP	0x1131		/* 82815 AGP */
#define USB_DEVICE_INTEL_82815_FULL_GRAPH	0x1132		/* 82815 Graphics */
#define USB_DEVICE_INTEL_82806AA	0x1161		/* 82806AA USB64 Hub Advanced Programmable Interrupt Controller */
#define USB_DEVICE_INTEL_ADI_BECC	0x1162		/* ADI i80200 Big Endian Companion Chip */
#define USB_DEVICE_INTEL_X1000_USBE_0	0x11c3		/* Quark X1000 USBe Root Port */
#define USB_DEVICE_INTEL_X1000_USBE_1	0x11c4		/* Quark X1000 USBe Root Port */
#define USB_DEVICE_INTEL_IXP1200	0x1200		/* IXP1200 Network Processor */
#define USB_DEVICE_INTEL_82559ER	0x1209		/* 82559ER Fast Ethernet LAN Controller */
#define USB_DEVICE_INTEL_82092AA	0x1222		/* 82092AA IDE Controller */
#define USB_DEVICE_INTEL_SAA7116	0x1223		/* SAA7116 */
#define USB_DEVICE_INTEL_82452_PB	0x1225		/* 82452KX/GX Orion Extended Express Processor to USB Bridge */
#define USB_DEVICE_INTEL_82596	0x1226		/* 82596 LAN Controller */
#define USB_DEVICE_INTEL_EEPRO100	0x1227		/* EE Pro 100 10/100 Fast Ethernet */
#define USB_DEVICE_INTEL_EEPRO100S	0x1228		/* EE Pro 100 Smart 10/100 Fast Ethernet */
#define USB_DEVICE_INTEL_8255X	0x1229		/* 8255x Fast Ethernet LAN Controller */
#define USB_DEVICE_INTEL_82437FX	0x122d		/* 82437FX (TSC) System Controller */
#define USB_DEVICE_INTEL_82371FB_ISA	0x122e		/* 82371FB (PIIX) USB-ISA Bridge */
#define USB_DEVICE_INTEL_82371FB_IDE	0x1230		/* 82371FB (PIIX) IDE Controller */
#define USB_DEVICE_INTEL_82371MX	0x1234		/* 82371MX (MPIIX) Mobile USB I/O IDE Xcelerator */
#define USB_DEVICE_INTEL_82437MX	0x1235		/* 82437MX (MTSC) Mobile System Controller */
#define USB_DEVICE_INTEL_82441FX	0x1237		/* 82441FX (PMC) USB and Memory Controller */
#define USB_DEVICE_INTEL_82380AB	0x123c		/* 82380AB (MISA) Mobile USB-ISA Bridge */
#define USB_DEVICE_INTEL_82380FB	0x124b		/* 82380FB (MUSB2) Mobile USB-USB Bridge */
#define USB_DEVICE_INTEL_82439HX	0x1250		/* 82439HX (TXC) System Controller */
#define USB_DEVICE_INTEL_82870P2_PPB	0x1460		/* 82870P2 P64H2 USB-USB Bridge */
#define USB_DEVICE_INTEL_82870P2_IOxAPIC	0x1461		/* 82870P2 P64H2 IOxAPIC */
#define USB_DEVICE_INTEL_82870P2_HPLUG	0x1462		/* 82870P2 P64H2 Hot Plug Controller */
#define USB_DEVICE_INTEL_82801I_82567V_3	0x1501		/* i82567V-3 LAN Controller */
#define USB_DEVICE_INTEL_PCH2_LV_LM	0x1502		/* 82579LM Gigabit Network Connection */
#define USB_DEVICE_INTEL_PCH2_LV_V	0x1503		/* 82579V Gigabit Network Connection */
#define USB_DEVICE_INTEL_82576_NS	0x150a		/* 82576 gigabit Ethernet */
#define USB_DEVICE_INTEL_82583V	0x150c		/* i82583V 1000baseT Ethernet */
#define USB_DEVICE_INTEL_82576_SERDES_QUAD	0x150d		/* 82576 quad-gigabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82580_COPPER	0x150e		/* 82580 1000BaseT Ethernet */
#define USB_DEVICE_INTEL_82580_FIBER	0x150f		/* 82580 1000BaseX Ethernet */
#define USB_DEVICE_INTEL_82580_SERDES	0x1510		/* 82580 1000BaseT Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82580_SGMII	0x1511		/* 82580 gigabit Ethernet (SGMII) */
#define USB_DEVICE_INTEL_82580_COPPER_DUAL	0x1516		/* 82580 dual-1000BaseT Ethernet */
#define USB_DEVICE_INTEL_82576_NS_SERDES	0x1518		/* 82576 gigabit Ethernet (SERDES) */
#define USB_DEVICE_INTEL_82580_ER	0x151d		/* 82580 1000BaseT Ethernet */
#define USB_DEVICE_INTEL_82580_ER_DUAL	0x151e		/* 82580 dual-1000BaseT Ethernet */
#define USB_DEVICE_INTEL_I350_VF	0x1520		/* I350 Gigabit Network Connection Virtual Function */
#define USB_DEVICE_INTEL_I350_COPPER	0x1521		/* I350 Gigabit Network Connection */
#define USB_DEVICE_INTEL_I350_FIBER	0x1522		/* I350 Gigabit Fiber Network Connection */
#define USB_DEVICE_INTEL_I350_SERDES	0x1523		/* I350 Gigabit Backplane Connection */
#define USB_DEVICE_INTEL_I350_SGMII	0x1524		/* I350 Gigabit Connection */
#define USB_DEVICE_INTEL_82801J_D_BM_V	0x1525		/* 82567V LAN Controller */
#define USB_DEVICE_INTEL_82576_QUAD_COPPER_ET2	0x1526		/* 82576 quad-1000BaseT Ethernet */
#define USB_DEVICE_INTEL_82580_QUAD_FIBER	0x1527		/* 82580 quad-1000BaseX Ethernet */
#define USB_DEVICE_INTEL_X540_AT2	0x1528		/* X540-AT2 10Gbase-T Ethernet */
#define USB_DEVICE_INTEL_82576_VF_HV	0x152d		/* 82576 1000BaseT Ethernet Virtual Function */
#define USB_DEVICE_INTEL_I350_VF_HV	0x152f		/* I350 Gigabit Network Connection Virtual Function */
#define USB_DEVICE_INTEL_I210_T1	0x1533		/* I210-T1 Ethernet Server Adapter */
#define USB_DEVICE_INTEL_I210_COPPER_OEM1	0x1534		/* I210 Ethernet (COPPER OEM) */
#define USB_DEVICE_INTEL_I210_COPPER_IT	0x1535		/* I210 Ethernet (COPPER IT) */
#define USB_DEVICE_INTEL_I210_FIBER	0x1536		/* I210 Ethernet (FIBER) */
#define USB_DEVICE_INTEL_I210_SERDES	0x1537		/* I210 Ethernet (SERDES) */
#define USB_DEVICE_INTEL_I210_SGMII	0x1538		/* I210 Ethernet (SGMII) */
#define USB_DEVICE_INTEL_I211_COPPER	0x1539		/* I211 Ethernet (COPPER) */
#define USB_DEVICE_INTEL_I217_LM	0x153a		/* I217-LM Ethernet Connection */
#define USB_DEVICE_INTEL_I217_V	0x153b		/* I217-V Ethernet Connection */
#define USB_DEVICE_INTEL_I350_DA4	0x1546		/* I350 Quad port Gigabit Connection */
#define USB_DEVICE_INTEL_82599_SFP_SF2	0x154d		/* 82599 (SFP+) 10 GbE Controller */
#define USB_DEVICE_INTEL_I218_V	0x1559		/* I218-V Ethernet Connection */
#define USB_DEVICE_INTEL_I218_LM	0x155a		/* I218-LM Ethernet Connection */
#define USB_DEVICE_INTEL_I210_COPPER_WOF	0x157b		/* I210 Ethernet (COPPER) */
#define USB_DEVICE_INTEL_I210_SERDES_WOF	0x157c		/* I210 Ethernet (SERDES) */
#define USB_DEVICE_INTEL_I218_LM2	0x15a0		/* I218-LM Ethernet Connection */
#define USB_DEVICE_INTEL_I218_V2	0x15a1		/* I218-V Ethernet Connection */
#define USB_DEVICE_INTEL_I218_LM3	0x15a2		/* I218-LM Ethernet Connection */
#define USB_DEVICE_INTEL_I218_V3	0x15a3		/* I218-V Ethernet Connection */
#define USB_DEVICE_INTEL_80960_RP	0x1960		/* ROB-in i960RP Microprocessor */
#define USB_DEVICE_INTEL_80960RM_2	0x1962		/* i960 RM USB-USB */
#define USB_DEVICE_INTEL_82840_HB	0x1a21		/* 82840 Host */
#define USB_DEVICE_INTEL_82840_AGP	0x1a23		/* 82840 AGP */
#define USB_DEVICE_INTEL_82840_USB	0x1a24		/* 82840 USB */
#define USB_DEVICE_INTEL_82845_HB	0x1a30		/* 82845 Host */
#define USB_DEVICE_INTEL_82845_AGP	0x1a31		/* 82845 AGP */
#define USB_DEVICE_INTEL_6SERIES_SATA_1	0x1c00		/* 6 Series SATA */
#define USB_DEVICE_INTEL_6SERIES_SATA_2	0x1c01		/* 6 Series SATA */
#define USB_DEVICE_INTEL_6SERIES_AHCI_1	0x1c02		/* 6 Series AHCI */
#define USB_DEVICE_INTEL_6SERIES_AHCI_2	0x1c03		/* 6 Series AHCI */
#define USB_DEVICE_INTEL_6SERIES_RAID_1	0x1c04		/* 6 Series RAID */
#define USB_DEVICE_INTEL_6SERIES_RAID_2	0x1c05		/* 6 Series RAID */
#define USB_DEVICE_INTEL_6SERIES_RAID_3	0x1c06		/* 6 Series RAID */
#define USB_DEVICE_INTEL_6SERIES_SATA_3	0x1c08		/* 6 Series SATA */
#define USB_DEVICE_INTEL_6SERIES_SATA_4	0x1c09		/* 6 Series SATA */
#define USB_DEVICE_INTEL_6SERIES_USBE_1	0x1c10		/* 6 Series USBE */
#define USB_DEVICE_INTEL_6SERIES_USBE_2	0x1c12		/* 6 Series USBE */
#define USB_DEVICE_INTEL_6SERIES_USBE_3	0x1c14		/* 6 Series USBE */
#define USB_DEVICE_INTEL_6SERIES_USBE_4	0x1c16		/* 6 Series USBE */
#define USB_DEVICE_INTEL_6SERIES_USBE_5	0x1c18		/* 6 Series USBE */
#define USB_DEVICE_INTEL_6SERIES_USBE_6	0x1c1a		/* 6 Series USBE */
#define USB_DEVICE_INTEL_6SERIES_USBE_7	0x1c1c		/* 6 Series USBE */
#define USB_DEVICE_INTEL_6SERIES_USBE_8	0x1c1e		/* 6 Series USBE */
#define USB_DEVICE_INTEL_6SERIES_HDA	0x1c20		/* 6 Series HD Audio */
#define USB_DEVICE_INTEL_6SERIES_SMB	0x1c22		/* 6 Series SMBus Controller */
#define USB_DEVICE_INTEL_6SERIES_THERM	0x1c24		/* 6 Series Thermal */
#define USB_DEVICE_INTEL_6SERIES_DMI	0x1c25		/* 6 Series DMI-USB */
#define USB_DEVICE_INTEL_6SERIES_EHCI_1	0x1c26		/* 6 Series USB */
#define USB_DEVICE_INTEL_6SERIES_EHCI_2	0x1c2d		/* 6 Series USB */
#define USB_DEVICE_INTEL_6SERIES_MEI	0x1c3a		/* 6 Series MEI */
#define USB_DEVICE_INTEL_6SERIES_KT	0x1c3d		/* 6 Series KT */
#define USB_DEVICE_INTEL_Z68_LPC	0x1c44		/* Z68 LPC */
#define USB_DEVICE_INTEL_P67_LPC	0x1c46		/* P67 LPC */
#define USB_DEVICE_INTEL_UM67_LPC	0x1c47		/* UM67 LPC */
#define USB_DEVICE_INTEL_HM65_LPC	0x1c49		/* HM65 LPC */
#define USB_DEVICE_INTEL_H67_LPC	0x1c4a		/* H67 LPC */
#define USB_DEVICE_INTEL_HM67_LPC	0x1c4b		/* HM67 LPC */
#define USB_DEVICE_INTEL_Q65_LPC	0x1c4c		/* Q65 LPC */
#define USB_DEVICE_INTEL_QS67_LPC	0x1c4d		/* QS67 LPC */
#define USB_DEVICE_INTEL_Q67_LPC	0x1c4e		/* Q67 LPC */
#define USB_DEVICE_INTEL_QM67_LPC	0x1c4f		/* QM67 LPC */
#define USB_DEVICE_INTEL_B65_LPC	0x1c50		/* B65 LPC */
#define USB_DEVICE_INTEL_C202_LPC	0x1c52		/* C202 LPC */
#define USB_DEVICE_INTEL_C204_LPC	0x1c54		/* C204 LPC */
#define USB_DEVICE_INTEL_C206_LPC	0x1c56		/* C206 LPC */
#define USB_DEVICE_INTEL_H61_LPC	0x1c5c		/* H61 LPC */
#define USB_DEVICE_INTEL_C600_SATA_1	0x1d00		/* C600/X79 SATA */
#define USB_DEVICE_INTEL_C600_AHCI	0x1d02		/* C600/X79 AHCI */
#define USB_DEVICE_INTEL_C600_RAID_1	0x1d04		/* C600/X79 RAID */
#define USB_DEVICE_INTEL_C600_RAID_2	0x1d06		/* C600/X79 Premium RAID */
#define USB_DEVICE_INTEL_C600_SATA_2	0x1d08		/* C600/X79 SATA */
#define USB_DEVICE_INTEL_C600_USBE_1	0x1d10		/* C600/X79 USBE */
#define USB_DEVICE_INTEL_C600_USBE_2	0x1d12		/* C600/X79 USBE */
#define USB_DEVICE_INTEL_C600_USBE_3	0x1d14		/* C600/X79 USBE */
#define USB_DEVICE_INTEL_C600_USBE_4	0x1d16		/* C600/X79 USBE */
#define USB_DEVICE_INTEL_C600_USBE_5	0x1d18		/* C600/X79 USBE */
#define USB_DEVICE_INTEL_C600_USBE_6	0x1d1a		/* C600/X79 USBE */
#define USB_DEVICE_INTEL_C600_USBE_7	0x1d1c		/* C600/X79 USBE */
#define USB_DEVICE_INTEL_C600_USBE_8	0x1d1e		/* C600/X79 USBE */
#define USB_DEVICE_INTEL_C600_HDA	0x1d20		/* C600 HD Audio */
#define USB_DEVICE_INTEL_C600_SMBUS	0x1d22		/* C600 SMBus Controller */
#define USB_DEVICE_INTEL_C600_THERM	0x1d24		/* C600 Thermal Management Controller */
#define USB_DEVICE_INTEL_C600_EHCI_1	0x1d26		/* C600 USB */
#define USB_DEVICE_INTEL_C600_EHCI_2	0x1d2d		/* C600 USB */
#define USB_DEVICE_INTEL_C600_LAN	0x1d33		/* C600 LAN */
#define USB_DEVICE_INTEL_C600_MEI_1	0x1d3a		/* C600 MEI */
#define USB_DEVICE_INTEL_C600_MEI_2	0x1d3b		/* C600 MEI */
#define USB_DEVICE_INTEL_C600_KT	0x1d3d		/* C600 KT */
#define USB_DEVICE_INTEL_C600_VUSBE	0x1d3e		/* C600 Virtual USBE */
#define USB_DEVICE_INTEL_C600_LPC	0x1d41		/* C600 LPC */
#define USB_DEVICE_INTEL_C600_SAS_1	0x1d60		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_SATA_1	0x1d61		/* C600 SAS Controller (SATA) */
#define USB_DEVICE_INTEL_C600_SAS_2	0x1d62		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_3	0x1d63		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_4	0x1d64		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_5	0x1d65		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_6	0x1d66		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_7	0x1d67		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_8	0x1d68		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_9	0x1d69		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_SATA_2	0x1d6a		/* C600 SAS Controller (SATA) */
#define USB_DEVICE_INTEL_C600_SAS_SATA_3	0x1d6b		/* C600/X79 SAS Controller (SATA) */
#define USB_DEVICE_INTEL_C600_SAS_10	0x1d6c		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_11	0x1d6d		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_12	0x1d6e		/* C600 SAS Controller */
#define USB_DEVICE_INTEL_C600_SAS_SATA_4	0x1d6f		/* C600 SAS Controller (SATA) */
#define USB_DEVICE_INTEL_C600_SMB_0	0x1d70		/* C600/X79 Series SMBus Controller */
#define USB_DEVICE_INTEL_C600_SMB_1	0x1d71		/* C606/C608 SMBus Controller */
#define USB_DEVICE_INTEL_C600_SMB_2	0x1d72		/* C608 SMBus Controller */
#define USB_DEVICE_INTEL_7SER_DT_SATA_1	0x1e00		/* 7 Series (desktop) SATA Controller */
#define USB_DEVICE_INTEL_7SER_MO_SATA_1	0x1e01		/* 7 Series (mobile) SATA Controller */
#define USB_DEVICE_INTEL_7SER_DT_SATA_AHCI	0x1e02		/* 7 Series (desktop) SATA Controller (AHCI) */
#define USB_DEVICE_INTEL_7SER_MO_SATA_AHCI	0x1e03		/* 7 Series (mobile) SATA Controller (AHCI) */
#define USB_DEVICE_INTEL_7SER_DT_SATA_RAID_2	0x1e04		/* 7 Series (desktop) SATA Controller (RAID) */
#define USB_DEVICE_INTEL_7SER_DT_SATA_RAID_3	0x1e06		/* 7 Series (desktop) SATA Controller (RAID) */
#define USB_DEVICE_INTEL_7SER_MO_SATA_RAID	0x1e07		/* 7 Series (mobile) SATA Controller (RAID) */
#define USB_DEVICE_INTEL_7SER_DT_SATA_2	0x1e08		/* 7 Series (desktop) SATA Controller */
#define USB_DEVICE_INTEL_7SER_MO_SATA_2	0x1e09		/* 7 Series (mobile) SATA Controller */
#define USB_DEVICE_INTEL_7SER_DT_SATA_RAID_1	0x1e0e		/* 7 Series (desktop) SATA Controller (RAID) */
#define USB_DEVICE_INTEL_7SERIES_USBE_1	0x1e10		/* 7 Series USBE */
#define USB_DEVICE_INTEL_7SERIES_USBE_2	0x1e12		/* 7 Series USBE */
#define USB_DEVICE_INTEL_7SERIES_USBE_3	0x1e14		/* 7 Series USBE */
#define USB_DEVICE_INTEL_7SERIES_USBE_4	0x1e16		/* 7 Series USBE */
#define USB_DEVICE_INTEL_7SERIES_USBE_5	0x1e18		/* 7 Series USBE */
#define USB_DEVICE_INTEL_7SERIES_USBE_6	0x1e1a		/* 7 Series USBE */
#define USB_DEVICE_INTEL_7SERIES_USBE_7	0x1e1c		/* 7 Series USBE */
#define USB_DEVICE_INTEL_7SERIES_USBE_8	0x1e1e		/* 7 Series USBE */
#define USB_DEVICE_INTEL_7SERIES_HDA	0x1e20		/* 7 Series HD Audio */
#define USB_DEVICE_INTEL_7SERIES_SMB	0x1e22		/* 7 Series SMBus Controller */
#define USB_DEVICE_INTEL_7SERIES_PPB	0x1e25		/* 7 Series USB-USB Bridge */
#define USB_DEVICE_INTEL_7SERIES_EHCI_1	0x1e26		/* 7 Series USB EHCI */
#define USB_DEVICE_INTEL_7SERIES_EHCI_2	0x1e2d		/* 7 Series USB EHCI */
#define USB_DEVICE_INTEL_7SERIES_XHCI	0x1e31		/* 7 Series USB xHCI */
#define USB_DEVICE_INTEL_7SERIES_MEI_1	0x1e3a		/* 7 Series MEI Controller */
#define USB_DEVICE_INTEL_7SERIES_MEI_2	0x1e3b		/* 7 Series MEI Controller */
#define USB_DEVICE_INTEL_7SERIES_IDE_R	0x1e3c		/* 7 Series IDE-R */
#define USB_DEVICE_INTEL_7SERIES_KT	0x1e3d		/* 7 Series KT */
#define USB_DEVICE_INTEL_Z77_LPC	0x1e44		/* Z77 LPC */
#define USB_DEVICE_INTEL_Z75_LPC	0x1e46		/* Z75 LPC */
#define USB_DEVICE_INTEL_Q77_LPC	0x1e47		/* Q77 LPC */
#define USB_DEVICE_INTEL_Q75_LPC	0x1e48		/* Q75 LPC */
#define USB_DEVICE_INTEL_B75_LPC	0x1e49		/* B75 LPC */
#define USB_DEVICE_INTEL_H77_LPC	0x1e4a		/* H77 LPC */
#define USB_DEVICE_INTEL_C216_LPC	0x1e53		/* C216 LPC */
#define USB_DEVICE_INTEL_MOBILE_QM77_LPC	0x1e55		/* Mobile QM77 LPC */
#define USB_DEVICE_INTEL_MOBILE_QS77_LPC	0x1e56		/* Mobile QS77 LPC */
#define USB_DEVICE_INTEL_MOBILE_HM77_LPC	0x1e57		/* Mobile HM77 LPC */
#define USB_DEVICE_INTEL_MOBILE_UM77_LPC	0x1e58		/* Mobile UM77 LPC */
#define USB_DEVICE_INTEL_MOBILE_HM76_LPC	0x1e59		/* Mobile HM76 LPC */
#define USB_DEVICE_INTEL_MOBILE_HM75_LPC	0x1e5d		/* Mobile HM75 LPC */
#define USB_DEVICE_INTEL_MOBILE_HM70_LPC	0x1e5e		/* Mobile HM70 LPC */
#define USB_DEVICE_INTEL_NM70_LPC	0x1e5f		/* NM70 LPC */
#define USB_DEVICE_INTEL_C2000_TROUTER_0	0x1f00		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_1	0x1f01		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_2	0x1f02		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_3	0x1f03		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_4	0x1f04		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_5	0x1f05		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_6	0x1f06		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_7	0x1f07		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_8	0x1f08		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_9	0x1f09		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_A	0x1f0a		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_B	0x1f0b		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_C	0x1f0c		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_D	0x1f0d		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_E	0x1f0e		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_TROUTER_F	0x1f0f		/* C2000 Transaction Router */
#define USB_DEVICE_INTEL_C2000_USBE_1	0x1f10		/* C2000 USBe Root Port */
#define USB_DEVICE_INTEL_C2000_USBE_2	0x1f11		/* C2000 USBe Root Port */
#define USB_DEVICE_INTEL_C2000_USBE_3	0x1f12		/* C2000 USBe Root Port */
#define USB_DEVICE_INTEL_C2000_USBE_4	0x1f13		/* C2000 USBe Root Port */
#define USB_DEVICE_INTEL_C2000_RAS	0x1f14		/* C2000 RAS */
#define USB_DEVICE_INTEL_C2000_SMBUS	0x1f15		/* C2000 SMBus 2.0 */
#define USB_DEVICE_INTEL_C2000_RCEC	0x1f16		/* C2000 RCEC */
#define USB_DEVICE_INTEL_C2000_IQIA_PHYS	0x1f18		/* C2000 IQIA Physical Function */
#define USB_DEVICE_INTEL_C2000_IQIA	0x1f19		/* C2000 IQIA */
#define USB_DEVICE_INTEL_C2000_SATA2	0x1f22		/* C2000 SATA2 */
#define USB_DEVICE_INTEL_C2000_USB	0x1f2c		/* C2000 USB 2.0 */
#define USB_DEVICE_INTEL_C2000_SATA3	0x1f32		/* C2000 SATA3 */
#define USB_DEVICE_INTEL_C2000_PCU_1	0x1f38		/* C2000 PCU */
#define USB_DEVICE_INTEL_C2000_PCU_2	0x1f39		/* C2000 PCU */
#define USB_DEVICE_INTEL_C2000_PCU_3	0x1f3a		/* C2000 PCU */
#define USB_DEVICE_INTEL_C2000_PCU_4	0x1f3b		/* C2000 PCU */
#define USB_DEVICE_INTEL_C2000_PCU_SMBUS	0x1f3c		/* C2000 PCU SMBus */
#define USB_DEVICE_INTEL_C2000_1000KX	0x1f40		/* C2000 Ethernet(1000BASE-KX) */
#define USB_DEVICE_INTEL_C2000_SGMII	0x1f41		/* C2000 Ethernet(SGMII) */
#define USB_DEVICE_INTEL_C2000_DUMMYGBE	0x1f42		/* C2000 Ethernet(Dummy function) */
#define USB_DEVICE_INTEL_C2000_25GBE	0x1f45		/* C2000 Ethernet(2.5Gbe) */
#define USB_DEVICE_INTEL_DH89XX_LPC	0x2310		/* DH89xx LPC Controller */
#define USB_DEVICE_INTEL_DH89XX_SATA_1	0x2323		/* DH89xx SATA Controller */
#define USB_DEVICE_INTEL_DH89XX_SATA_2	0x2326		/* DH89xx SATA Controller */
#define USB_DEVICE_INTEL_DH89XX_SMB	0x2330		/* DH89xx SMBus Host Controller */
#define USB_DEVICE_INTEL_DH89XX_THERMAL	0x2332		/* DH89xx Thermal Subsystem */
#define USB_DEVICE_INTEL_DH89XX_USB	0x2334		/* DH89xx USB EHCI */
#define USB_DEVICE_INTEL_DH89XX_USBE_1	0x2342		/* DH89xx USBe Root Port */
#define USB_DEVICE_INTEL_DH89XX_USBE_2	0x2344		/* DH89xx USBe Root Port */
#define USB_DEVICE_INTEL_DH89XX_USBE_3	0x2346		/* DH89xx USBe Root Port */
#define USB_DEVICE_INTEL_DH89XX_USBE_4	0x2348		/* DH89xx USBe Root Port */
#define USB_DEVICE_INTEL_DH89XX_WDT	0x2360		/* DH89xx Watchdog Timer for Core Reset */
#define USB_DEVICE_INTEL_DH89XX_MEI_1	0x2364		/* DH89xx MEI Controller */
#define USB_DEVICE_INTEL_DH89XX_MEI_2	0x2365		/* DH89xx MEI Controller */
#define USB_DEVICE_INTEL_82801AA_LPC	0x2410		/* 82801AA LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801AA_IDE	0x2411		/* 82801AA IDE Controller */
#define USB_DEVICE_INTEL_82801AA_USB	0x2412		/* 82801AA USB Controller */
#define USB_DEVICE_INTEL_82801AA_SMB	0x2413		/* 82801AA SMBus Controller */
#define USB_DEVICE_INTEL_82801AA_ACA	0x2415		/* 82801AA AC-97 Audio Controller */
#define USB_DEVICE_INTEL_82801AA_ACM	0x2416		/* 82801AA AC-97 USB Modem */
#define USB_DEVICE_INTEL_82801AA_HPB	0x2418		/* 82801AA Hub-USB Bridge */
#define USB_DEVICE_INTEL_82801AB_LPC	0x2420		/* 82801AB LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801AB_IDE	0x2421		/* 82801AB IDE Controller */
#define USB_DEVICE_INTEL_82801AB_USB	0x2422		/* 82801AB USB Controller */
#define USB_DEVICE_INTEL_82801AB_SMB	0x2423		/* 82801AB SMBus Controller */
#define USB_DEVICE_INTEL_82801AB_ACA	0x2425		/* 82801AB AC-97 Audio Controller */
#define USB_DEVICE_INTEL_82801AB_ACM	0x2426		/* 82801AB AC-97 USB Modem */
#define USB_DEVICE_INTEL_82801AB_HPB	0x2428		/* 82801AB Hub-USB Bridge */
#define USB_DEVICE_INTEL_82801BA_LPC	0x2440		/* 82801BA LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801BA_USB1	0x2442		/* 82801BA USB Controller */
#define USB_DEVICE_INTEL_82801BA_SMB	0x2443		/* 82801BA SMBus Controller */
#define USB_DEVICE_INTEL_82801BA_USB2	0x2444		/* 82801BA USB Controller */
#define USB_DEVICE_INTEL_82801BA_ACA	0x2445		/* 82801BA AC-97 Audio Controller */
#define USB_DEVICE_INTEL_82801BA_ACM	0x2446		/* 82801BA AC-97 USB Modem */
#define USB_DEVICE_INTEL_82801BAM_HPB	0x2448		/* 82801BAM Hub-USB Bridge */
#define USB_DEVICE_INTEL_82801BA_LAN	0x2449		/* 82801BA LAN Controller */
#define USB_DEVICE_INTEL_82801BAM_IDE	0x244a		/* 82801BAM IDE Controller */
#define USB_DEVICE_INTEL_82801BA_IDE	0x244b		/* 82801BA IDE Controller */
#define USB_DEVICE_INTEL_82801BAM_LPC	0x244c		/* 82801BAM LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801BA_HPB	0x244e		/* 82801BA Hub-USB Bridge */
#define USB_DEVICE_INTEL_82801E_LPC	0x2450		/* 82801E LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801E_SMB	0x2453		/* 82801E SMBus Controller */
#define USB_DEVICE_INTEL_82801E_LAN_1	0x2459		/* 82801E LAN Controller */
#define USB_DEVICE_INTEL_82801E_LAN_2	0x245d		/* 82801E LAN Controller */
#define USB_DEVICE_INTEL_82801CA_LPC	0x2480		/* 82801CA LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801CA_USB_1	0x2482		/* 82801CA USB Controller */
#define USB_DEVICE_INTEL_82801CA_SMB	0x2483		/* 82801CA SMBus Controller */
#define USB_DEVICE_INTEL_82801CA_USB_2	0x2484		/* 82801CA USB Controller */
#define USB_DEVICE_INTEL_82801CA_AC	0x2485		/* 82801CA AC'97 Audio Controller */
#define USB_DEVICE_INTEL_82801CA_MOD	0x2486		/* 82801CA AC'97 Modem Controller */
#define USB_DEVICE_INTEL_82801CA_USBC	0x2487		/* 82801CA USB Controller */
#define USB_DEVICE_INTEL_82801CA_IDE_1	0x248A		/* 82801CA IDE Controller */
#define USB_DEVICE_INTEL_82801CA_IDE_2	0x248B		/* 82801CA IDE Controller */
#define USB_DEVICE_INTEL_82801CAM_LPC	0x248C		/* 82801CAM LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801DB_LPC	0x24C0		/* 82801DB LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801DB_USB_1	0x24C2		/* 82801DB USB UHCI Controller */
#define USB_DEVICE_INTEL_82801DB_SMB	0x24C3		/* 82801DB SMBus Controller */
#define USB_DEVICE_INTEL_82801DB_USB_2	0x24C4		/* 82801DB USB UHCI Controller */
#define USB_DEVICE_INTEL_82801DB_AC	0x24C5		/* 82801DB AC97 Audio Controller */
#define USB_DEVICE_INTEL_82801DB_MOD	0x24C6		/* 82801DB AC97 Modem Controller */
#define USB_DEVICE_INTEL_82801DB_USB_3	0x24C7		/* 82801DB USB UHCI Controller */
#define USB_DEVICE_INTEL_82801DBM_IDE	0x24CA		/* 82801DBM IDE Controller */
#define USB_DEVICE_INTEL_82801DB_IDE	0x24CB		/* 82801DB IDE Controller (UltraATA/100) */
#define USB_DEVICE_INTEL_82801DBM_LPC	0x24CC		/* 82801DB LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801DB_USBC	0x24CD		/* 82801DB USB EHCI Controller */
#define USB_DEVICE_INTEL_82801EB_LPC	0x24D0		/* 82801EB LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801EB_SATA	0x24D1		/* 82801EB Serial ATA Controller */
#define USB_DEVICE_INTEL_82801EB_USB_0	0x24D2		/* 82801EB/ER USB UHCI Controller */
#define USB_DEVICE_INTEL_82801EB_SMB	0x24D3		/* 82801EB/ER SMBus Controller */
#define USB_DEVICE_INTEL_82801EB_USB_1	0x24D4		/* 82801EB/ER USB UHCI Controller */
#define USB_DEVICE_INTEL_82801EB_AC	0x24D5		/* 82801EB/ER AC'97 Audio Controller */
#define USB_DEVICE_INTEL_82801EB_MOD	0x24D6		/* 82801EB/ER AC'97 Modem Controller */
#define USB_DEVICE_INTEL_82801EB_USB_2	0x24D7		/* 82801EB/ER USB UHCI Controller */
#define USB_DEVICE_INTEL_82801EB_IDE	0x24DB		/* 82801EB/ER IDE Controller */
#define USB_DEVICE_INTEL_82801EB_EHCI	0x24DD		/* 82801EB/ER USB EHCI Controller */
#define USB_DEVICE_INTEL_82801EB_USB_3	0x24DE		/* 82801EB/ER USB UHCI Controller */
#define USB_DEVICE_INTEL_82801ER_SATA	0x24DF		/* 82801ER Serial ATA Controller */
#define USB_DEVICE_INTEL_82820_MCH	0x2501		/* 82820 MCH (Camino) */
#define USB_DEVICE_INTEL_82820_AGP	0x250f		/* 82820 AGP */
#define USB_DEVICE_INTEL_82850_HB	0x2530		/* 82850 Host */
#define USB_DEVICE_INTEL_82860_HB	0x2531		/* 82860 Host */
#define USB_DEVICE_INTEL_82850_AGP	0x2532		/* 82850/82860 AGP */
#define USB_DEVICE_INTEL_82860_USB1	0x2533		/* 82860 USB-USB */
#define USB_DEVICE_INTEL_82860_USB2	0x2534		/* 82860 USB-USB */
#define USB_DEVICE_INTEL_82860_USB3	0x2535		/* 82860 USB-USB */
#define USB_DEVICE_INTEL_82860_USB4	0x2536		/* 82860 USB-USB */
#define USB_DEVICE_INTEL_E7500_HB	0x2540		/* E7500 MCH Host */
#define USB_DEVICE_INTEL_E7500_DRAM	0x2541		/* E7500 MCH DRAM Controller */
#define USB_DEVICE_INTEL_E7500_HI_B1	0x2543		/* E7500 MCH HI_B vppb 1 */
#define USB_DEVICE_INTEL_E7500_HI_B2	0x2544		/* E7500 MCH HI_B vppb 2 */
#define USB_DEVICE_INTEL_E7500_HI_C1	0x2545		/* E7500 MCH HI_C vppb 1 */
#define USB_DEVICE_INTEL_E7500_HI_C2	0x2546		/* E7500 MCH HI_C vppb 2 */
#define USB_DEVICE_INTEL_E7500_HI_D1	0x2547		/* E7500 MCH HI_D vppb 1 */
#define USB_DEVICE_INTEL_E7500_HI_D2	0x2548		/* E7500 MCH HI_D vppb 2 */
#define USB_DEVICE_INTEL_E7501_HB	0x254c		/* E7501 MCH Host */
#define USB_DEVICE_INTEL_E7505_HB	0x2550		/* E7505 MCH Host */
#define USB_DEVICE_INTEL_E7505_RAS	0x2551		/* E7505 MCH RAS Controller */
#define USB_DEVICE_INTEL_E7505_AGP	0x2552		/* E7505 MCH Host-AGP Bridge */
#define USB_DEVICE_INTEL_E7505_HI_B1	0x2553		/* E7505 MCH HI_B USB-USB Bridge */
#define USB_DEVICE_INTEL_E7505_HI_B2	0x2554		/* E7505 MCH HI_B USB-USB Error Reporting */
#define USB_DEVICE_INTEL_82845G_DRAM	0x2560		/* 82845G/GL DRAM Controller / Host-Hub I/F Bridge */
#define USB_DEVICE_INTEL_82845G_AGP	0x2561		/* 82845G/GL Host-AGP Bridge */
#define USB_DEVICE_INTEL_82845G_IGD	0x2562		/* 82845G/GL Integrated Graphics Device */
#define USB_DEVICE_INTEL_82865_HB	0x2570		/* 82865 Host */
#define USB_DEVICE_INTEL_82865_AGP	0x2571		/* 82865 AGP */
#define USB_DEVICE_INTEL_82865_IGD	0x2572		/* 82865G Integrated Graphics Device */
#define USB_DEVICE_INTEL_82801EB_HPB	0x2573		/* 82801EB Hub-USB Bridge */
#define USB_DEVICE_INTEL_82875P_HB	0x2578		/* 82875P Host */
#define USB_DEVICE_INTEL_82875P_AGP	0x2579		/* 82875P AGP */
#define USB_DEVICE_INTEL_82875P_CSA	0x257b		/* 82875P USB-CSA Bridge */
#define USB_DEVICE_INTEL_82915G_HB	0x2580		/* 82915P/G/GL Host */
#define USB_DEVICE_INTEL_82915G_EX	0x2581		/* 82915P/G/GL USB Express Bridge */
#define USB_DEVICE_INTEL_82915G_IGD	0x2582		/* 82915G/GL Integrated Graphics Device */
#define USB_DEVICE_INTEL_82925X_HB	0x2584		/* 82925X Host */
#define USB_DEVICE_INTEL_82925X_EX	0x2585		/* 82925X USB Express Bridge */
#define USB_DEVICE_INTEL_E7221_HB	0x2588		/* E7221 Host Bridge */
#define USB_DEVICE_INTEL_E7221_IGD	0x258a		/* E7221 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82915GM_HB	0x2590		/* 82915PM/GM/GMS,82910GML Host Bridge */
#define USB_DEVICE_INTEL_82915GM_EX	0x2591		/* 82915PM/GM USB Express Bridge */
#define USB_DEVICE_INTEL_82915GM_IGD	0x2592		/* 82915GM/GMS,82910GML Integrated Graphics Device */
#define USB_DEVICE_INTEL_6300ESB_LPC	0x25a1		/* 6300ESB LPC Interface Bridge */
#define USB_DEVICE_INTEL_6300ESB_IDE	0x25a2		/* 6300ESB IDE Controller */
#define USB_DEVICE_INTEL_6300ESB_SATA	0x25a3		/* 6300ESB SATA Controller */
#define USB_DEVICE_INTEL_6300ESB_SMB	0x25a4		/* 6300ESB SMBus Controller */
#define USB_DEVICE_INTEL_6300ESB_ACA	0x25a6		/* 6300ESB AC'97 Audio Controller */
#define USB_DEVICE_INTEL_6300ESB_ACM	0x25a7		/* 6300ESB AC'97 Modem Controller */
#define USB_DEVICE_INTEL_6300ESB_USB_0	0x25a9		/* 6300ESB USB UHCI Controller */
#define USB_DEVICE_INTEL_6300ESB_USB_1	0x25aa		/* 6300ESB USB UHCI Controller */
#define USB_DEVICE_INTEL_6300ESB_WDT	0x25ab		/* 6300ESB Watchdog Timer */
#define USB_DEVICE_INTEL_6300ESB_APIC	0x25ac		/* 6300ESB Advanced Interrupt Controller */
#define USB_DEVICE_INTEL_6300ESB_EHCI	0x25ad		/* 6300ESB USB EHCI Controller */
#define USB_DEVICE_INTEL_6300ESB_USBX	0x25ae		/* 6300ESB USB-X Bridge */
#define USB_DEVICE_INTEL_6300ESB_RAID	0x25b0		/* 6300ESB SATA RAID Controller */
#define USB_DEVICE_INTEL_5000X_MCH	0x25c0		/* 5000X Memory Controller Hub */
#define USB_DEVICE_INTEL_5000_USBE_1	0x25e2		/* 5000 Series Chipset USB Express x4 Port 2 */
#define USB_DEVICE_INTEL_5000_USBE_2	0x25e3		/* 5000 Series Chipset USB Express x4 Port 3 */
#define USB_DEVICE_INTEL_5000_USBE_3	0x25e4		/* 5000 Series Chipset USB Express x4 Port 4 */
#define USB_DEVICE_INTEL_5000_USBE_4	0x25e4		/* 5000 Series Chipset USB Express x4 Port 5 */
#define USB_DEVICE_INTEL_5000_USBE_5	0x25e6		/* 5000 Series Chipset USB Express x4 Port 6 */
#define USB_DEVICE_INTEL_5000_USBE_6	0x25e7		/* 5000 Series Chipset USB Express x4 Port 7 */
#define USB_DEVICE_INTEL_5000_FSB_REG	0x25f0		/* 5000 Series Chipset FSB Registers */
#define USB_DEVICE_INTEL_5000_RESERVED_1	0x25f1		/* 5000 Series Chipset Reserved Registers */
#define USB_DEVICE_INTEL_5000_RESERVED_2	0x25f3		/* 5000 Series Chipset Reserved Registers */
#define USB_DEVICE_INTEL_5000_FBD_1	0x25f5		/* 5000 Series Chipset FBD Registers */
#define USB_DEVICE_INTEL_5000_FBD_2	0x25f6		/* 5000 Series Chipset FBD Registers */
#define USB_DEVICE_INTEL_5000_USBE_7	0x25f7		/* 5000 Series Chipset USB Express x8 Port 2-3 */
#define USB_DEVICE_INTEL_5000_USBE_8	0x25f8		/* 5000 Series Chipset USB Express x8 Port 4-5 */
#define USB_DEVICE_INTEL_5000_USBE_9	0x25f9		/* 5000 Series Chipset USB Express x8 Port 6-7 */
#define USB_DEVICE_INTEL_5000X_USBE	0x25fa		/* 5000X USB Express x16 Port 4-7 */
#define USB_DEVICE_INTEL_82801FB_LPC	0x2640		/* 82801FB LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801FBM_LPC	0x2641		/* 82801FBM ICH6M LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801FB_SATA	0x2651		/* 82801FB Serial ATA Controller */
#define USB_DEVICE_INTEL_82801FR_SATA	0x2652		/* 82801FR Serial ATA Controller */
#define USB_DEVICE_INTEL_82801FBM_SATA	0x2653		/* 82801FBM Serial ATA Controller */
#define USB_DEVICE_INTEL_82801FB_USB_0	0x2658		/* 82801FB/FR USB UHCI Controller */
#define USB_DEVICE_INTEL_82801FB_USB_1	0x2659		/* 82801FB/FR USB UHCI Controller */
#define USB_DEVICE_INTEL_82801FB_USB_2	0x265a		/* 82801FB/FR USB UHCI Controller */
#define USB_DEVICE_INTEL_82801FB_USB_3	0x265b		/* 82801FB/FR USB UHCI Controller */
#define USB_DEVICE_INTEL_82801FB_EHCI	0x265c		/* 82801FB/FR USB EHCI Controller */
#define USB_DEVICE_INTEL_82801FB_EXP_0	0x2660		/* 82801FB/FR USB Express Port #0 */
#define USB_DEVICE_INTEL_82801FB_EXP_1	0x2662		/* 82801FB/FR USB Express Port #1 */
#define USB_DEVICE_INTEL_82801FB_EXP_2	0x2664		/* 82801FB/FR USB Express Port #2 */
#define USB_DEVICE_INTEL_82801FB_HDA	0x2668		/* 82801FB/FR High Definition Audio Controller */
#define USB_DEVICE_INTEL_82801FB_SMB	0x266a		/* 82801FB/FR SMBus Controller */
#define USB_DEVICE_INTEL_82801FB_LAN	0x266c		/* 82801FB LAN Controller */
#define USB_DEVICE_INTEL_82801FB_ACM	0x266d		/* 82801FB/FR AC'97 Modem Controller */
#define USB_DEVICE_INTEL_82801FB_AC	0x266e		/* 82801FB/FR AC'97 Audio Controller */
#define USB_DEVICE_INTEL_82801FB_IDE	0x266f		/* 82801FB/FR IDE Controller */
#define USB_DEVICE_INTEL_63XXESB_LPC	0x2670		/* 63xxESB LPC Interface Bridge */
#define USB_DEVICE_INTEL_63XXESB_SATA	0x2680		/* 63xxESB Serial ATA Controller */
#define USB_DEVICE_INTEL_63XXESB_SATA_AHCI	0x2681		/* 63xxESB AHCI Serial ATA Controller */
#define USB_DEVICE_INTEL_63XXESB_USB_0	0x2688		/* 63xxESB USB UHCI Controller */
#define USB_DEVICE_INTEL_63XXESB_USB_1	0x2689		/* 63xxESB USB UHCI Controller */
#define USB_DEVICE_INTEL_63XXESB_USB_2	0x268a		/* 63xxESB USB UHCI Controller */
#define USB_DEVICE_INTEL_63XXESB_USB_3	0x268b		/* 63xxESB USB UHCI Controller */
#define USB_DEVICE_INTEL_63XXESB_EHCI	0x268c		/* 63xxESB USB EHCI Controller */
#define USB_DEVICE_INTEL_63XXESB_EXP_1	0x2690		/* 63xxESB USB Express Port #1 */
#define USB_DEVICE_INTEL_63XXESB_EXP_2	0x2692		/* 63xxESB USB Express Port #2 */
#define USB_DEVICE_INTEL_63XXESB_EXP_3	0x2694		/* 63xxESB USB Express Port #3 */
#define USB_DEVICE_INTEL_63XXESB_EXP_4	0x2696		/* 63xxESB USB Express Port #4 */
#define USB_DEVICE_INTEL_63XXESB_HDA	0x269a		/* 63xxESB High Definition Audio Controller */
#define USB_DEVICE_INTEL_63XXESB_SMB	0x269b		/* 63xxESB SMBus Controller */
#define USB_DEVICE_INTEL_63XXESB_IDE	0x269e		/* 63xxESB IDE Controller */
#define USB_DEVICE_INTEL_82945P_MCH	0x2770		/* 82945G/P Memory Controller Hub */
#define USB_DEVICE_INTEL_82945P_EXP	0x2771		/* 82945G/P USB Express Bridge */
#define USB_DEVICE_INTEL_82945P_IGD	0x2772		/* 82945G/P Integrated Graphics Device */
#define USB_DEVICE_INTEL_82955X_HB	0x2774		/* 82955X Host */
#define USB_DEVICE_INTEL_82955X_EXP	0x2775		/* 82955X USB Express Bridge */
#define USB_DEVICE_INTEL_E7230_HB	0x2778		/* E7230 Host */
#define USB_DEVICE_INTEL_E7230_EXP	0x2779		/* E7230 USB Express Bridge */
#define USB_DEVICE_INTEL_82975X_EXP_2	0x277a		/* 82975X USB Express Bridge */
#define USB_DEVICE_INTEL_82975X_HB	0x277c		/* 82975X Host */
#define USB_DEVICE_INTEL_82975X_EXP	0x277d		/* 82975X USB Express Bridge */
#define USB_DEVICE_INTEL_82915G_IGDC	0x2782		/* 82915G/GL IGD Companion */
#define USB_DEVICE_INTEL_82915GM_IGDC	0x2792		/* 82915GM/GMS IGD Companion */
#define USB_DEVICE_INTEL_82945GM_HB	0x27a0		/* 82945GM/PM/GMS Host Bridge */
#define USB_DEVICE_INTEL_82945GM_IGD	0x27a2		/* 82945GM/PM/GMS Integrated Graphics Device */
#define USB_DEVICE_INTEL_82945GM_IGD_1	0x27a6		/* 82945GM/PM/GMS Integrated Graphics Device */
#define USB_DEVICE_INTEL_82945GME_HB	0x27ac		/* 82945GME Host Bridge */
#define USB_DEVICE_INTEL_82945GME_IGD	0x27ae		/* 82945GME Integrated Graphics Device */
#define USB_DEVICE_INTEL_82801GH_LPC	0x27b0		/* 82801GH LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801G_LPC	0x27b8		/* 82801GB/GR LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801GBM_LPC	0x27b9		/* 82801GBM LPC Interface Bridge */
#define USB_DEVICE_INTEL_NM10_LPC	0x27bc		/* NM10 Family LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801GHM_LPC	0x27bd		/* 82801GHM LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801G_SATA	0x27c0		/* 82801GB/GR SATA Controller */
#define USB_DEVICE_INTEL_82801G_SATA_AHCI	0x27c1		/* 82801GB/GR AHCI SATA Controller */
#define USB_DEVICE_INTEL_82801G_SATA_RAID	0x27c3		/* 82801GB/GR RAID SATA Controller */
#define USB_DEVICE_INTEL_82801GBM_SATA	0x27c4		/* 82801GBM/GHM SATA Controller */
#define USB_DEVICE_INTEL_82801GBM_AHCI	0x27c5		/* 82801GBM AHCI SATA Controller */
#define USB_DEVICE_INTEL_82801GHM_RAID	0x27c6		/* 82801GHM SATA RAID Controller */
#define USB_DEVICE_INTEL_82801G_USB_1	0x27c8		/* 82801GB/GR USB UHCI Controller */
#define USB_DEVICE_INTEL_82801G_USB_2	0x27c9		/* 82801GB/GR USB UHCI Controller */
#define USB_DEVICE_INTEL_82801G_USB_3	0x27ca		/* 82801GB/GR USB UHCI Controller */
#define USB_DEVICE_INTEL_82801G_USB_4	0x27cb		/* 82801GB/GR USB UHCI Controller */
#define USB_DEVICE_INTEL_82801G_EHCI	0x27cc		/* 82801GB/GR USB EHCI Controller */
#define USB_DEVICE_INTEL_82801G_EXP_1	0x27d0		/* 82801GB/GR USB Express Port #1 */
#define USB_DEVICE_INTEL_82801G_EXP_2	0x27d2		/* 82801GB/GR USB Express Port #2 */
#define USB_DEVICE_INTEL_82801G_EXP_3	0x27d4		/* 82801GB/GR USB Express Port #3 */
#define USB_DEVICE_INTEL_82801G_EXP_4	0x27d6		/* 82801GB/GR USB Express Port #4 */
#define USB_DEVICE_INTEL_82801G_HDA	0x27d8		/* 82801GB/GR High Definition Audio Controller */
#define USB_DEVICE_INTEL_82801G_SMB	0x27da		/* 82801GB/GR SMBus Controller */
#define USB_DEVICE_INTEL_82801G_LAN	0x27dc		/* 82801GB/GR LAN Controller */
#define USB_DEVICE_INTEL_82801G_ACM	0x27dd		/* 82801GB/GR AC'97 Modem Controller */
#define USB_DEVICE_INTEL_82801G_ACA	0x27de		/* 82801GB/GR AC'97 Audio Controller */
#define USB_DEVICE_INTEL_82801G_IDE	0x27df		/* 82801GB/GR IDE Controller */
#define USB_DEVICE_INTEL_82801G_EXP_5	0x27e0		/* 82801GB/GR USB Express Port #5 */
#define USB_DEVICE_INTEL_82801G_EXP_6	0x27e2		/* 82801GB/GR USB Express Port #6 */
#define USB_DEVICE_INTEL_82801H_LPC	0x2810		/* 82801H LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801HEM_LPC	0x2811		/* 82801HEM LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801HH_LPC	0x2812		/* 82801HH LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801HO_LPC	0x2814		/* 82801HO LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801HBM_LPC	0x2815		/* 82801HBM LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801H_SATA_1	0x2820		/* 82801H SATA Controller */
#define USB_DEVICE_INTEL_82801H_SATA_AHCI6	0x2821		/* 82801H AHCI SATA Controller w/ 6 ports */
#define USB_DEVICE_INTEL_82801H_SATA_RAID	0x2822		/* 82801H RAID SATA Controller */
#define USB_DEVICE_INTEL_82801H_SATA_AHCI4	0x2824		/* 82801H AHCI SATA Controller w/ 4 ports */
#define USB_DEVICE_INTEL_82801H_SATA_2	0x2825		/* 82801H SATA Controller */
#define USB_DEVICE_INTEL_82801HEM_SATA	0x2828		/* 82801HEM SATA Controller */
#define USB_DEVICE_INTEL_82801HBM_SATA_1	0x2829		/* 82801HBM SATA Controller */
#define USB_DEVICE_INTEL_82801HBM_SATA_2	0x282a		/* 82081HBM SATA Controller */
#define USB_DEVICE_INTEL_82801H_USB_1	0x2830		/* 82801H USB UHCI Controller */
#define USB_DEVICE_INTEL_82801H_USB_2	0x2831		/* 82801H USB UHCI Controller */
#define USB_DEVICE_INTEL_82801H_USB_3	0x2832		/* 82801H USB UHCI Controller */
#define USB_DEVICE_INTEL_82801H_USB_4	0x2834		/* 82801H USB UHCI Controller */
#define USB_DEVICE_INTEL_82801H_USB_5	0x2835		/* 82801H USB UHCI Controller */
#define USB_DEVICE_INTEL_82801H_EHCI_1	0x2836		/* 82801H USB EHCI Controller */
#define USB_DEVICE_INTEL_82801H_EHCI_2	0x283a		/* 82801H USB EHCI Controller */
#define USB_DEVICE_INTEL_82801H_SMB	0x283e		/* 82801H SMBus Controller */
#define USB_DEVICE_INTEL_82801H_EXP_1	0x283f		/* 82801H USB Express Port #1 */
#define USB_DEVICE_INTEL_82801H_EXP_2	0x2841		/* 82801H USB Express Port #2 */
#define USB_DEVICE_INTEL_82801H_EXP_3	0x2843		/* 82801H USB Express Port #3 */
#define USB_DEVICE_INTEL_82801H_EXP_4	0x2845		/* 82801H USB Express Port #4 */
#define USB_DEVICE_INTEL_82801H_EXP_5	0x2847		/* 82801H USB Express Port #5 */
#define USB_DEVICE_INTEL_82801H_EXP_6	0x2849		/* 82801H USB Express Port #6 */
#define USB_DEVICE_INTEL_82801H_HDA	0x284b		/* 82801H High Definition Audio Controller */
#define USB_DEVICE_INTEL_82801H_THERMAL	0x284f		/* 82801H Thermal Controller */
#define USB_DEVICE_INTEL_82801HBM_IDE	0x2850		/* 82801H IDE Controller */
#define USB_DEVICE_INTEL_82801IH_LPC	0x2912		/* 82801IH LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801IO_LPC	0x2914		/* 82801IO LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801IR_LPC	0x2916		/* 82801IR LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801IEM_LPC	0x2917		/* 82801IEM LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801IB_LPC	0x2918		/* 82801IB LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801IM_LPC	0x2919		/* 82801IM LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801I_SATA_1	0x2920		/* 82801I SATA Controller w/ 4 ports */
#define USB_DEVICE_INTEL_82801I_SATA_2	0x2921		/* 82801I SATA Controller w/ 2 ports */
#define USB_DEVICE_INTEL_82801I_SATA_AHCI6	0x2922		/* 82801I AHCI SATA Controller w/ 6 ports */
#define USB_DEVICE_INTEL_82801I_SATA_AHCI4	0x2923		/* 82801I AHCI SATA Controller w/ 4 ports */
#define USB_DEVICE_INTEL_82801I_SATA_3	0x2926		/* 82801I SATA Controller w/ 2 ports */
#define USB_DEVICE_INTEL_82801I_SATA_4	0x2928		/* 82801I Mobile AHCI SATA Controller with 2 ports */
#define USB_DEVICE_INTEL_82801I_SATA_5	0x2929		/* 82801I Mobile AHCI SATA Controller with 4 ports */
#define USB_DEVICE_INTEL_82801I_SATA_6	0x292d		/* 82801I Mobile AHCI SATA Controller with 2 ports */
#define USB_DEVICE_INTEL_82801I_SATA_7	0x292e		/* 82801I Mobile AHCI SATA Controller */
#define USB_DEVICE_INTEL_82801I_SMB	0x2930		/* 82801I SMBus Controller */
#define USB_DEVICE_INTEL_82801I_THERMAL	0x2932		/* 82801I Thermal Controller */
#define USB_DEVICE_INTEL_82801I_USB_1	0x2934		/* 82801I USB UHCI Controller */
#define USB_DEVICE_INTEL_82801I_USB_2	0x2935		/* 82801I USB UHCI Controller */
#define USB_DEVICE_INTEL_82801I_USB_3	0x2936		/* 82801I USB UHCI Controller */
#define USB_DEVICE_INTEL_82801I_USB_4	0x2937		/* 82801I USB UHCI Controller */
#define USB_DEVICE_INTEL_82801I_USB_5	0x2938		/* 82801I USB UHCI Controller */
#define USB_DEVICE_INTEL_82801I_USB_6	0x2939		/* 82801I USB UHCI Controller */
#define USB_DEVICE_INTEL_82801I_EHCI_1	0x293a		/* 82801I USB EHCI Controller */
#define USB_DEVICE_INTEL_82801I_EHCI_2	0x293c		/* 82801I USB EHCI Controller */
#define USB_DEVICE_INTEL_82801I_HDA	0x293e		/* 82801I High Definition Audio Controller */
#define USB_DEVICE_INTEL_82801I_EXP_1	0x2940		/* 82801I USB Express Port #1 */
#define USB_DEVICE_INTEL_82801I_EXP_2	0x2942		/* 82801I USB Express Port #2 */
#define USB_DEVICE_INTEL_82801I_EXP_3	0x2944		/* 82801I USB Express Port #3 */
#define USB_DEVICE_INTEL_82801I_EXP_4	0x2946		/* 82801I USB Express Port #4 */
#define USB_DEVICE_INTEL_82801I_EXP_5	0x2948		/* 82801I USB Express Port #5 */
#define USB_DEVICE_INTEL_82801I_EXP_6	0x294a		/* 82801I USB Express Port #6 */
#define USB_DEVICE_INTEL_82801I_IGP_C	0x294c		/* 82801I (C) LAN Controller */
#define USB_DEVICE_INTEL_82946GZ_HB	0x2970		/* 82946GZ Host Bridge */
#define USB_DEVICE_INTEL_82946GZ_IGD	0x2972		/* 82946GZ Integrated Graphics Device */
#define USB_DEVICE_INTEL_82946GZ_KT	0x2977		/* 82946GZ KT */
#define USB_DEVICE_INTEL_82G35_HB	0x2980		/* 82G35 Host Bridge */
#define USB_DEVICE_INTEL_82G35_IGD	0x2982		/* 82G35 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82G35_IGD_1	0x2983		/* 82G35 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82965Q_HB	0x2990		/* 82965Q Host Bridge */
#define USB_DEVICE_INTEL_82965Q_EXP	0x2991		/* 82965Q USB Express Bridge */
#define USB_DEVICE_INTEL_82965Q_IGD	0x2992		/* 82965Q Integrated Graphics Device */
#define USB_DEVICE_INTEL_82965Q_IGD_1	0x2993		/* 82965Q Integrated Graphics Device */
#define USB_DEVICE_INTEL_82Q965_KT	0x2997		/* 82Q965 KT */
#define USB_DEVICE_INTEL_82965G_HB	0x29a0		/* 82965G Host Bridge */
#define USB_DEVICE_INTEL_82965G_EXP	0x29a1		/* 82965G USB Express Bridge */
#define USB_DEVICE_INTEL_82965G_IGD	0x29a2		/* 82965G Integrated Graphics Device */
#define USB_DEVICE_INTEL_82965G_IGD_1	0x29a3		/* 82965G Integrated Graphics Device */
#define USB_DEVICE_INTEL_82P965_KT	0x29a7		/* 82P965/G965 KT */
#define USB_DEVICE_INTEL_82Q35_HB	0x29b0		/* 82Q35 Host Bridge */
#define USB_DEVICE_INTEL_82Q35_EXP	0x29b1		/* 82Q35 USB Express Bridge */
#define USB_DEVICE_INTEL_82Q35_IGD	0x29b2		/* 82Q35 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82Q35_IGD_1	0x29b3		/* 82Q35 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82Q35_KT	0x29b7		/* 82Q35 KT */
#define USB_DEVICE_INTEL_82G33_HB	0x29c0		/* 82G33/P35 Host Bridge */
#define USB_DEVICE_INTEL_82G33_EXP	0x29c1		/* 82G33 USB Express Port */
#define USB_DEVICE_INTEL_82G33_IGD	0x29c2		/* 82G33 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82G33_IGD_1	0x29c3		/* 82G33 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82801I_LAN	0x29c4		/* 82801I LAN Controller */
#define USB_DEVICE_INTEL_82G33_KT	0x29c7		/* 82G33/G31/P35/P31 KT */
#define USB_DEVICE_INTEL_82Q33_HB	0x29d0		/* 82Q35 Host Bridge */
#define USB_DEVICE_INTEL_82Q33_EXP	0x29d1		/* 82Q35 USB Express Bridge */
#define USB_DEVICE_INTEL_82Q33_IGD	0x29d2		/* 82Q35 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82Q33_IGD_1	0x29d3		/* 82Q35 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82Q33_KT	0x29d7		/* 82Q33 KT */
#define USB_DEVICE_INTEL_82X38_HB	0x29e0		/* 82X38 Host Bridge */
#define USB_DEVICE_INTEL_82X38_USBE_1	0x29e1		/* 82X38 Host-Primary USBe Bridge */
#define USB_DEVICE_INTEL_82X38_HECI	0x29e4		/* 82X38 HECI */
#define USB_DEVICE_INTEL_82X38_KT	0x29e7		/* 82X38 KT */
#define USB_DEVICE_INTEL_82X38_USBE_2	0x29e9		/* 82X38 Host-Secondary USBe Bridge */
#define USB_DEVICE_INTEL_3200_HB	0x29f0		/* 3200/3210 Host */
#define USB_DEVICE_INTEL_3200_USBE	0x29f1		/* 3200/3210 USBE */
#define USB_DEVICE_INTEL_3200_KT	0x29f7		/* 3200 KT */
#define USB_DEVICE_INTEL_82965PM_HB	0x2a00		/* 82965PM Host Bridge */
#define USB_DEVICE_INTEL_80862A01	0x2a01		/* 80862A01 Mobile USB Express Root Port */
#define USB_DEVICE_INTEL_82965PM_IGD	0x2a02		/* 82965PM Integrated Graphics Device */
#define USB_DEVICE_INTEL_82965PM_IGD_1	0x2a03		/* 82965PM Integrated Graphics Device */
#define USB_DEVICE_INTEL_82965PM_MEI	0x2a04		/* 82965PM MEI Controller */
#define USB_DEVICE_INTEL_82965PM_IDE	0x2a06		/* 82965PM IDE Interface */
#define USB_DEVICE_INTEL_82965PM_KT	0x2a07		/* 82965PM/GM KT */
#define USB_DEVICE_INTEL_82965GME_HB	0x2a10		/* 82965GME Host Bridge */
#define USB_DEVICE_INTEL_82965GME_IGD	0x2a12		/* 82965GME Integrated Graphics Device */
#define USB_DEVICE_INTEL_82965GME_KT	0x2a17		/* 82965GME KT */
#define USB_DEVICE_INTEL_82GM45_HB	0x2a40		/* 82GM45 Host Bridge */
#define USB_DEVICE_INTEL_82GM45_IGD	0x2a42		/* 82GM45 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82GM45_IGD_1	0x2a43		/* 82GM45 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82GM45_KT	0x2a47		/* 82GM45 KT */
#define USB_DEVICE_INTEL_82IGD_E_HB	0x2e00		/* 82IGD_E Host Bridge */
#define USB_DEVICE_INTEL_82IGD_E_IGD	0x2e02		/* 82IGD_E Integrated Graphics */
#define USB_DEVICE_INTEL_82Q45_KT	0x2e07		/* 82Q45 KT */
#define USB_DEVICE_INTEL_82Q45_HB	0x2e10		/* 82Q45 Host Bridge */
#define USB_DEVICE_INTEL_82Q45_EXP	0x2e11		/* 82Q45 USB Express Bridge */
#define USB_DEVICE_INTEL_82Q45_IGD	0x2e12		/* 82Q45 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82Q45_IGD_1	0x2e13		/* 82Q45 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82G45_HB	0x2e20		/* 82G45 Host Bridge */
#define USB_DEVICE_INTEL_82G45_IGD	0x2e22		/* 82G45 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82G41_HB	0x2e30		/* 82G41 Host Bridge */
#define USB_DEVICE_INTEL_82G41_IGD	0x2e32		/* 82G41 Integrated Graphics Device */
#define USB_DEVICE_INTEL_82B43_HB	0x2e40		/* 82B43 Host Bridge */
#define USB_DEVICE_INTEL_82B43_IGD	0x2e42		/* 82B43 Integrated Graphics Device */
#define USB_DEVICE_INTEL_31244	0x3200		/* 31244 Serial ATA Controller */
#define USB_DEVICE_INTEL_82855PM_DDR	0x3340		/* 82855PM MCH Host Controller */
#define USB_DEVICE_INTEL_82855PM_AGP	0x3341		/* 82855PM Host-AGP Bridge */
#define USB_DEVICE_INTEL_82855PM_PM	0x3342		/* 82855PM Power Management Controller */
#define USB_DEVICE_INTEL_63XXESB_EXP_UP	0x3500		/* 63xxESB USB Express Upstream Port */
#define USB_DEVICE_INTEL_63XXESB_USBX	0x350c		/* 63xxESB USB Express to USB-X Bridge */
#define USB_DEVICE_INTEL_63XXESB_EXP_DN_1	0x3510		/* 63xxESB USB Express Downstream Port #1 */
#define USB_DEVICE_INTEL_63XXESB_EXP_DN_2	0x3514		/* 63xxESB USB Express Downstream Port #2 */
#define USB_DEVICE_INTEL_63XXESB_EXP_DN_3	0x3518		/* 63xxESB USB Express Downstream Port #3 */
#define USB_DEVICE_INTEL_82830MP_IO_1	0x3575		/* 82830MP CPU to I/O Bridge 1 */
#define USB_DEVICE_INTEL_82830MP_AGP	0x3576		/* 82830MP CPU to AGP Bridge */
#define USB_DEVICE_INTEL_82830MP_IV	0x3577		/* 82830MP Integrated Video */
#define USB_DEVICE_INTEL_82830MP_IO_2	0x3578		/* 82830MP CPU to I/O Bridge 2 */
#define USB_DEVICE_INTEL_82855GM_MCH	0x3580		/* 82855GM Host-Hub Controller */
#define USB_DEVICE_INTEL_82855GM_AGP	0x3581		/* 82855GM Host-AGP Bridge */
#define USB_DEVICE_INTEL_82855GM_IGD	0x3582		/* 82855GM GMCH Integrated Graphics Device */
#define USB_DEVICE_INTEL_82855GM_MC	0x3584		/* 82855GM GMCH Memory Controller */
#define USB_DEVICE_INTEL_82855GM_CP	0x3585		/* 82855GM GMCH Configuration Process */
#define USB_DEVICE_INTEL_E7525_MCH	0x3590		/* E7525 Memory Controller Hub */
#define USB_DEVICE_INTEL_E7525_MCHER	0x3591		/* E7525 Error Reporting Device */
#define USB_DEVICE_INTEL_E7525_USBE_A	0x3595		/* E7525 USB Express Port A */
#define USB_DEVICE_INTEL_E7525_USBE_A1	0x3596		/* E7525 USB Express Port A1 */
#define USB_DEVICE_INTEL_E7525_USBE_B	0x3597		/* E7525 USB Express Port B */
#define USB_DEVICE_INTEL_82801JD_SATA_IDE	0x3a00		/* 82801JD SATA Controller (IDE mode) */
#define USB_DEVICE_INTEL_82801JD_SATA_AHCI	0x3a02		/* 82801JD SATA Controller (AHCI mode) */
#define USB_DEVICE_INTEL_82801JD_SATA_RAID	0x3a02		/* 82801JD SATA Controller (RAID mode) */
#define USB_DEVICE_INTEL_82801JD_SATA_IDE2	0x3a06		/* 82801JD SATA Controller (IDE mode) */
#define USB_DEVICE_INTEL_82801JDO_LPC	0x3a14		/* 82801JDO LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801JIR_LPC	0x3a16		/* 82801JIR LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801JIB_LPC	0x3a18		/* 82801JIB LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801JD_LPC	0x3a1a		/* 82801JD LPC Interface Bridge */
#define USB_DEVICE_INTEL_82801JI_SATA_IDE	0x3a20		/* 82801JI SATA Controller (IDE mode) */
#define USB_DEVICE_INTEL_82801JI_SATA_AHCI	0x3a22		/* 82801JI SATA Controller (AHCI mode) */
#define USB_DEVICE_INTEL_82801JI_SATA_RAID	0x3a25		/* 82801JI SATA Controller (RAID mode) */
#define USB_DEVICE_INTEL_82801JI_SATA_IDE2	0x3a26		/* 82801JI SATA Controller (IDE mode) */
#define USB_DEVICE_INTEL_82801JI_SMB	0x3a30		/* 82801JI SMBus Controller */
#define USB_DEVICE_INTEL_82801JI_THERMAL	0x3a30		/* 82801JI Thermal Controller */
#define USB_DEVICE_INTEL_82801JI_USB_1	0x3a34		/* 82801JI USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JI_USB_2	0x3a35		/* 82801JI USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JI_USB_3	0x3a36		/* 82801JI USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JI_USB_4	0x3a37		/* 82801JI USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JI_USB_5	0x3a38		/* 82801JI USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JI_USB_6	0x3a39		/* 82801JI USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JI_EHCI_1	0x3a3a		/* 82801JI USB EHCI Controller */
#define USB_DEVICE_INTEL_82801JI_EHCI_2	0x3a3c		/* 82801JI USB EHCI Controller */
#define USB_DEVICE_INTEL_82801JI_HDA	0x3a3e		/* 82801JI High Definition Audio Controller */
#define USB_DEVICE_INTEL_82801JI_USBE_1	0x3a40		/* 82801JI USB Express Port */
#define USB_DEVICE_INTEL_82801JI_USBE_2	0x3a42		/* 82801JI USB Express Port */
#define USB_DEVICE_INTEL_82801JI_USBE_3	0x3a44		/* 82801JI USB Express Port */
#define USB_DEVICE_INTEL_82801JI_USBE_4	0x3a46		/* 82801JI USB Express Port */
#define USB_DEVICE_INTEL_82801JI_USBE_5	0x3a48		/* 82801JI USB Express Port */
#define USB_DEVICE_INTEL_82801JI_USBE_6	0x3a4a		/* 82801JI USB Express Port */
#define USB_DEVICE_INTEL_82801JI_LAN	0x3a4c		/* 82801JI LAN Controller */
#define USB_DEVICE_INTEL_82801JD_SMB	0x3a60		/* 82801JD SMBus Controller */
#define USB_DEVICE_INTEL_82801JD_THERMAL	0x3a62		/* 82801JD Thermal Controller */
#define USB_DEVICE_INTEL_82801JD_USB_1	0x3a64		/* 82801JD USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JD_USB_2	0x3a65		/* 82801JD USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JD_USB_3	0x3a66		/* 82801JD USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JD_USB_4	0x3a67		/* 82801JD USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JD_USB_5	0x3a68		/* 82801JD USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JD_USB_6	0x3a69		/* 82801JD USB UHCI Controller */
#define USB_DEVICE_INTEL_82801JD_EHCI_1	0x3a6a		/* 82801JD USB EHCI Controller */
#define USB_DEVICE_INTEL_82801JD_EHCI_2	0x3a6c		/* 82801JD USB EHCI Controller */
#define USB_DEVICE_INTEL_82801JD_HDA	0x3a6e		/* 82801JD High Definition Audio Controller */
#define USB_DEVICE_INTEL_82801JD_USBE_1	0x3a70		/* 82801JD USB Express Port */
#define USB_DEVICE_INTEL_82801JD_USBE_2	0x3a72		/* 82801JD USB Express Port */
#define USB_DEVICE_INTEL_82801JD_USBE_3	0x3a74		/* 82801JD USB Express Port */
#define USB_DEVICE_INTEL_82801JD_USBE_4	0x3a76		/* 82801JD USB Express Port */
#define USB_DEVICE_INTEL_82801JD_USBE_5	0x3a78		/* 82801JD USB Express Port */
#define USB_DEVICE_INTEL_82801JD_USBE_6	0x3a7a		/* 82801JD USB Express Port */
#define USB_DEVICE_INTEL_82801JD_LAN	0x3a7c		/* 82801JD LAN Controller */
#define USB_DEVICE_INTEL_P55_LPC	0x3b02		/* P55 LPC Interface Bridge */
#define USB_DEVICE_INTEL_PM55_LPC	0x3b03		/* PM55 LPC Interface Bridge */
#define USB_DEVICE_INTEL_H55_LPC	0x3b06		/* H55 LPC Interface Bridge */
#define USB_DEVICE_INTEL_QM57_LPC	0x3b07		/* QM57 LPC Interface Bridge */
#define USB_DEVICE_INTEL_H57_LPC	0x3b08		/* H57 LPC Interface Bridge */
#define USB_DEVICE_INTEL_HM55_LPC	0x3b09		/* HM55 LPC Interface Bridge */
#define USB_DEVICE_INTEL_Q57_LPC	0x3b0a		/* Q57 LPC Interface Bridge */
#define USB_DEVICE_INTEL_HM57_LPC	0x3b0b		/* HM57 LPC Interface Bridge */
#define USB_DEVICE_INTEL_QS57_LPC	0x3b0f		/* QS57 LPC Interface Bridge */
#define USB_DEVICE_INTEL_3400_LPC	0x3b12		/* 3400 LPC Interface Bridge */
#define USB_DEVICE_INTEL_3420_LPC	0x3b14		/* 3420 LPC Interface Bridge */
#define USB_DEVICE_INTEL_3450_LPC	0x3b16		/* 3450 LPC Interface Bridge */
#define USB_DEVICE_INTEL_3400_SATA_1	0x3b20		/* 3400 SATA */
#define USB_DEVICE_INTEL_3400_SATA_2	0x3b21		/* 3400 SATA */
#define USB_DEVICE_INTEL_3400_AHCI_1	0x3b22		/* 3400 AHCI */
#define USB_DEVICE_INTEL_3400_AHCI_2	0x3b23		/* 3400 AHCI */
#define USB_DEVICE_INTEL_3400_RAID_1	0x3b25		/* 3400 RAID */
#define USB_DEVICE_INTEL_3400_SATA_3	0x3b26		/* 3400 SATA */
#define USB_DEVICE_INTEL_3400_SATA_4	0x3b28		/* 3400 SATA */
#define USB_DEVICE_INTEL_3400_AHCI_3	0x3b29		/* 3400 AHCI */
#define USB_DEVICE_INTEL_3400_RAID_2	0x3b2c		/* 3400 RAID */
#define USB_DEVICE_INTEL_3400_SATA_5	0x3b2d		/* 3400 SATA */
#define USB_DEVICE_INTEL_3400_SATA_6	0x3b2e		/* 3400 SATA */
#define USB_DEVICE_INTEL_3400_AHCI_4	0x3b2f		/* 3400 AHCI */
#define USB_DEVICE_INTEL_3400_SMB	0x3b30		/* 3400 SMBus */
#define USB_DEVICE_INTEL_3400_THERMAL	0x3b32		/* 3400 Thermal */
#define USB_DEVICE_INTEL_3400_EHCI_1	0x3b34		/* 3400 USB EHCI */
#define USB_DEVICE_INTEL_3400_UHCI_1	0x3b36		/* 3400 USB */
#define USB_DEVICE_INTEL_3400_UHCI_2	0x3b37		/* 3400 USB */
#define USB_DEVICE_INTEL_3400_UHCI_3	0x3b38		/* 3400 USB */
#define USB_DEVICE_INTEL_3400_UHCI_4	0x3b39		/* 3400 USB */
#define USB_DEVICE_INTEL_3400_UHCI_5	0x3b3a		/* 3400 USB */
#define USB_DEVICE_INTEL_3400_UHCI_6	0x3b3b		/* 3400 USB */
#define USB_DEVICE_INTEL_3400_EHCI_2	0x3b3c		/* 3400 USB ECHI */
#define USB_DEVICE_INTEL_3400_UHCI_7	0x3b3e		/* 3400 USB */
#define USB_DEVICE_INTEL_3400_UHCI_8	0x3b3f		/* 3400 USB */
#define USB_DEVICE_INTEL_3400_USBE_1	0x3b42		/* 3400 USBE */
#define USB_DEVICE_INTEL_3400_USBE_2	0x3b44		/* 3400 USBE */
#define USB_DEVICE_INTEL_3400_USBE_3	0x3b46		/* 3400 USBE */
#define USB_DEVICE_INTEL_3400_USBE_4	0x3b48		/* 3400 USBE */
#define USB_DEVICE_INTEL_3400_USBE_5	0x3b4a		/* 3400 USBE */
#define USB_DEVICE_INTEL_3400_USBE_6	0x3b4c		/* 3400 USBE */
#define USB_DEVICE_INTEL_3400_USBE_7	0x3b4e		/* 3400 USBE */
#define USB_DEVICE_INTEL_3400_USBE_8	0x3b50		/* 3400 USBE */
#define USB_DEVICE_INTEL_3400_HDA	0x3b56		/* 3400 HD Audio */
#define USB_DEVICE_INTEL_QS57_HDA	0x3b57		/* QS57 HD Audio */
#define USB_DEVICE_INTEL_3400_MEI_1	0x3b64		/* 3400 MEI */
#define USB_DEVICE_INTEL_3400_MEI_2	0x3b65		/* 3400 MEI */
#define USB_DEVICE_INTEL_3400_PT_IDER	0x3b66		/* 3400 PT IDER */
#define USB_DEVICE_INTEL_3400_KT	0x3b67		/* 3400 KT */
#define USB_DEVICE_INTEL_E5_HB	0x3c00		/* E5 Host */
#define USB_DEVICE_INTEL_E5_USBE_1	0x3c02		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_USBE_2	0x3c03		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_USBE_3	0x3c04		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_USBE_4	0x3c05		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_USBE_5	0x3c06		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_USBE_6	0x3c07		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_USBE_7	0x3c08		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_USBE_8	0x3c09		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_USBE_9	0x3c0a		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_USBE_10	0x3c0b		/* E5 USBE */
#define USB_DEVICE_INTEL_E5_DMA_1	0x3c20		/* E5 DMA */
#define USB_DEVICE_INTEL_E5_DMA_2	0x3c21		/* E5 DMA */
#define USB_DEVICE_INTEL_E5_DMA_3	0x3c22		/* E5 DMA */
#define USB_DEVICE_INTEL_E5_DMA_4	0x3c23		/* E5 DMA */
#define USB_DEVICE_INTEL_E5_DMA_5	0x3c24		/* E5 DMA */
#define USB_DEVICE_INTEL_E5_DMA_6	0x3c25		/* E5 DMA */
#define USB_DEVICE_INTEL_E5_DMA_7	0x3c26		/* E5 DMA */
#define USB_DEVICE_INTEL_E5_DMA_8	0x3c27		/* E5 DMA */
#define USB_DEVICE_INTEL_E5_ADDRMAP	0x3c28		/* E5 Address Map */
#define USB_DEVICE_INTEL_E5_ERR	0x3c2a		/* E5 Error Reporting */
#define USB_DEVICE_INTEL_E5_IOAPIC	0x3c2c		/* E5 I/O APIC */
#define USB_DEVICE_INTEL_5400_HB	0x4000		/* 5400 Host */
#define USB_DEVICE_INTEL_5400A_HB	0x4001		/* 5400A Host */
#define USB_DEVICE_INTEL_5400B_HB	0x4003		/* 5400B Host */
#define USB_DEVICE_INTEL_5400_USBE_1	0x4021		/* 5400 USBE */
#define USB_DEVICE_INTEL_5400_USBE_2	0x4022		/* 5400 USBE */
#define USB_DEVICE_INTEL_5400_USBE_3	0x4023		/* 5400 USBE */
#define USB_DEVICE_INTEL_5400_USBE_4	0x4024		/* 5400 USBE */
#define USB_DEVICE_INTEL_5400_USBE_5	0x4025		/* 5400 USBE */
#define USB_DEVICE_INTEL_5400_USBE_6	0x4026		/* 5400 USBE */
#define USB_DEVICE_INTEL_5400_USBE_7	0x4027		/* 5400 USBE */
#define USB_DEVICE_INTEL_5400_USBE_8	0x4028		/* 5400 USBE */
#define USB_DEVICE_INTEL_5400_USBE_9	0x4029		/* 5400 USBE */
#define USB_DEVICE_INTEL_IOAT_SNB	0x402f		/* I/OAT SNB */
#define USB_DEVICE_INTEL_5400_FSBINT	0x4030		/* 5400 FSB/Boot/Interrupt */
#define USB_DEVICE_INTEL_5400_CE	0x4031		/* 5400 Coherency Engine */
#define USB_DEVICE_INTEL_5400_IOAPIC	0x4032		/* 5400 IOAPIC */
#define USB_DEVICE_INTEL_5400_RAS_0	0x4035		/* 5400 RAS */
#define USB_DEVICE_INTEL_5400_RAS_1	0x4036		/* 5400 RAS */
#define USB_DEVICE_INTEL_E600_VGA	0x4108		/* E600 Integrated VGA */
#define USB_DEVICE_INTEL_E600_HB	0x4114		/* E600 Host */
#define USB_DEVICE_INTEL_PRO_WL_2200BG	0x4220		/* PRO/Wireless LAN 2200BG Mini-USB Adapter */
#define USB_DEVICE_INTEL_PRO_WL_2225BG	0x4221		/* PRO/Wireless LAN 2225BG Mini-USB Adapter */
#define USB_DEVICE_INTEL_PRO_WL_3945ABG_1	0x4222		/* PRO/Wireless LAN 3945ABG Mini-USB Adapter */
#define USB_DEVICE_INTEL_PRO_WL_2915ABG_1	0x4223		/* PRO/Wireless LAN 2915ABG Mini-USB Adapter */
#define USB_DEVICE_INTEL_PRO_WL_2915ABG_2	0x4224		/* PRO/Wireless LAN 2915ABG Mini-USB Adapter */
#define USB_DEVICE_INTEL_PRO_WL_3945ABG_2	0x4227		/* PRO/Wireless LAN 3945ABG Mini-USB Adapter */
#define USB_DEVICE_INTEL_WIFI_LINK_4965_1	0x4229		/* Wireless WiFi Link 4965 */
#define USB_DEVICE_INTEL_WIFI_LINK_6000_3X3_1	0x422b		/* Centrino Ultimate-N 6300 */
#define USB_DEVICE_INTEL_WIFI_LINK_6000_IPA_1	0x422c		/* Centrino Advanced-N 6200 */
#define USB_DEVICE_INTEL_WIFI_LINK_4965_3	0x422d		/* Wireless WiFi Link 4965 */
#define USB_DEVICE_INTEL_WIFI_LINK_4965_2	0x4230		/* Wireless WiFi Link 4965 */
#define USB_DEVICE_INTEL_WIFI_LINK_5100_1	0x4232		/* WiFi Link 5100 */
#define USB_DEVICE_INTEL_WIFI_LINK_4965_4	0x4233		/* Wireless WiFi Link 4965 */
#define USB_DEVICE_INTEL_WIFI_LINK_5300_1	0x4235		/* WiFi Link 5300 */
#define USB_DEVICE_INTEL_WIFI_LINK_5300_2	0x4236		/* WiFi Link 5300 */
#define USB_DEVICE_INTEL_WIFI_LINK_5100_2	0x4237		/* WiFi Link 5100 */
#define USB_DEVICE_INTEL_WIFI_LINK_6000_3X3_2	0x4238		/* Centrino Ultimate-N 6300 */
#define USB_DEVICE_INTEL_WIFI_LINK_6000_IPA_2	0x4239		/* Centrino Advanced-N 6200 */
#define USB_DEVICE_INTEL_WIFI_LINK_5350_1	0x423a		/* WiFi Link 5350 */
#define USB_DEVICE_INTEL_WIFI_LINK_5350_2	0x423b		/* WiFi Link 5350 */
#define USB_DEVICE_INTEL_WIFI_LINK_5150_1	0x423c		/* WiFi Link 5150 */
#define USB_DEVICE_INTEL_WIFI_LINK_5150_2	0x423d		/* WiFi Link 5150 */
#define USB_DEVICE_INTEL_EP80579_HB	0x5020		/* EP80579 Host */
#define USB_DEVICE_INTEL_EP80579_MEM	0x5021		/* EP80579 Memory */
#define USB_DEVICE_INTEL_EP80579_EDMA	0x5023		/* EP80579 EDMA */
#define USB_DEVICE_INTEL_EP80579_USBE_1	0x5024		/* EP80579 USBE */
#define USB_DEVICE_INTEL_EP80579_USBE_2	0x5025		/* EP80579 USBE */
#define USB_DEVICE_INTEL_EP80579_SATA	0x5028		/* EP80579 SATA */
#define USB_DEVICE_INTEL_EP80579_AHCI	0x5029		/* EP80579 AHCI */
#define USB_DEVICE_INTEL_EP80579_ASU	0x502c		/* EP80579 ASU */
#define USB_DEVICE_INTEL_EP80579_RESERVED1	0x5030		/* EP80579 Reserved */
#define USB_DEVICE_INTEL_EP80579_LPC	0x5031		/* EP80579 LPC */
#define USB_DEVICE_INTEL_EP80579_SMB	0x5032		/* EP80579 SMBus */
#define USB_DEVICE_INTEL_EP80579_UHCI	0x5033		/* EP80579 USB */
#define USB_DEVICE_INTEL_EP80579_EHCI	0x5035		/* EP80579 USB */
#define USB_DEVICE_INTEL_EP80579_PPB	0x5037		/* EP80579 USB-USB bridge */
#define USB_DEVICE_INTEL_EP80579_CAN_1	0x5039		/* EP80579 CANbus */
#define USB_DEVICE_INTEL_EP80579_CAN_2	0x503a		/* EP80579 CANbus */
#define USB_DEVICE_INTEL_EP80579_SERIAL	0x503b		/* EP80579 Serial */
#define USB_DEVICE_INTEL_EP80579_1588	0x503c		/* EP80579 1588 */
#define USB_DEVICE_INTEL_EP80579_LEB	0x503d		/* EP80579 LEB */
#define USB_DEVICE_INTEL_EP80579_GCU	0x503e		/* EP80579 GCU */
#define USB_DEVICE_INTEL_EP80579_RESERVED2	0x503f		/* EP80579 Reserved */
#define USB_DEVICE_INTEL_EP80579_LAN_1	0x5040		/* EP80579 LAN */
#define USB_DEVICE_INTEL_EP80579_LAN_2	0x5044		/* EP80579 LAN */
#define USB_DEVICE_INTEL_EP80579_LAN_3	0x5048		/* EP80579 LAN */
#define USB_DEVICE_INTEL_80312_ATU	0x530d		/* 80310 ATU */
#define USB_DEVICE_INTEL_82371SB_ISA	0x7000		/* 82371SB (PIIX3) USB-ISA Bridge */
#define USB_DEVICE_INTEL_82371SB_IDE	0x7010		/* 82371SB (PIIX3) IDE Interface */
#define USB_DEVICE_INTEL_82371SB_USB	0x7020		/* 82371SB (PIIX3) USB Host Controller */
#define USB_DEVICE_INTEL_82437VX	0x7030		/* 82437VX (TVX) System Controller */
#define USB_DEVICE_INTEL_82439TX	0x7100		/* 82439TX (MTXC) System Controller */
#define USB_DEVICE_INTEL_82371AB_ISA	0x7110		/* 82371AB (PIIX4) USB-ISA Bridge */
#define USB_DEVICE_INTEL_82371AB_IDE	0x7111		/* 82371AB (PIIX4) IDE Controller */
#define USB_DEVICE_INTEL_82371AB_USB	0x7112		/* 82371AB (PIIX4) USB Host Controller */
#define USB_DEVICE_INTEL_82371AB_PMC	0x7113		/* 82371AB (PIIX4) Power Management Controller */
#define USB_DEVICE_INTEL_82810_MCH	0x7120		/* 82810 Memory Controller Hub */
#define USB_DEVICE_INTEL_82810_GC	0x7121		/* 82810 Graphics Controller */
#define USB_DEVICE_INTEL_82810_DC100_MCH	0x7122		/* 82810-DC100 Memory Controller Hub */
#define USB_DEVICE_INTEL_82810_DC100_GC	0x7123		/* 82810-DC100 Graphics Controller */
#define USB_DEVICE_INTEL_82810E_MCH	0x7124		/* 82810E Memory Controller Hub */
#define USB_DEVICE_INTEL_82810E_GC	0x7125		/* 82810E Graphics Controller */
#define USB_DEVICE_INTEL_82443LX	0x7180		/* 82443LX USB AGP Controller */
#define USB_DEVICE_INTEL_82443LX_AGP	0x7181		/* 82443LX AGP Interface */
#define USB_DEVICE_INTEL_82443BX	0x7190		/* 82443BX Host Bridge/Controller */
#define USB_DEVICE_INTEL_82443BX_AGP	0x7191		/* 82443BX AGP Interface */
#define USB_DEVICE_INTEL_82443BX_NOAGP	0x7192		/* 82443BX Host Bridge/Controller (AGP disabled) */
#define USB_DEVICE_INTEL_82440MX	0x7194		/* 82443MX Host Bridge/Controller */
#define USB_DEVICE_INTEL_82440MX_ACA	0x7195		/* 82443MX AC-97 Audio Controller */
#define USB_DEVICE_INTEL_82440MX_ISA	0x7198		/* 82443MX USB-ISA Bridge */
#define USB_DEVICE_INTEL_82440MX_IDE	0x7199		/* 82443MX IDE Controller */
#define USB_DEVICE_INTEL_82440MX_USB	0x719a		/* 82443MX USB Host Controller */
#define USB_DEVICE_INTEL_82440MX_PMC	0x719b		/* 82443MX Power Management Controller */
#define USB_DEVICE_INTEL_82443GX	0x71a0		/* 82443GX Host Bridge/Controller */
#define USB_DEVICE_INTEL_82443GX_AGP	0x71a1		/* 82443GX AGP Interface */
#define USB_DEVICE_INTEL_82443GX_NOAGP	0x71a2		/* 82443GX Host Bridge/Controller (AGP disabled) */
#define USB_DEVICE_INTEL_I740	0x7800		/* i740 Graphics Accelerator */
#define USB_DEVICE_INTEL_SCH_IDE	0x811a		/* SCH IDE Controller */
#define USB_DEVICE_INTEL_E600_HDA	0x811b		/* E600 HD Audio */
#define USB_DEVICE_INTEL_E600_USBB_0	0x8180		/* E600 Virtual USB-USB Bridge */
#define USB_DEVICE_INTEL_E600_USBB_1	0x8181		/* E600 Virtual USB-USB Bridge */
#define USB_DEVICE_INTEL_E600_GVD	0x8182		/* E600 Integrated Graphic Video Display */
#define USB_DEVICE_INTEL_E600_USBB_2	0x8184		/* E600 Virtual USB-USB Bridge */
#define USB_DEVICE_INTEL_E600_USBB_3	0x8185		/* E600 Virtual USB-USB Bridge */
#define USB_DEVICE_INTEL_E600_LPC	0x8186		/* Atom Processor E6xx LPC Bridge */
#define USB_DEVICE_INTEL_USB450_PB	0x84c4		/* 82454KX/GX USB Bridge (PB) */
#define USB_DEVICE_INTEL_USB450_MC	0x84c5		/* 82451KX/GX Memory Controller (MC) */
#define USB_DEVICE_INTEL_82451NX_MIOC	0x84ca		/* 82451NX Memory & I/O Controller (MIOC) */
#define USB_DEVICE_INTEL_82451NX_PXB	0x84cb		/* 82451NX USB Expander Bridge (PXB) */

#define USB_DEVICE_INTEL_EG20T_USBB	0x8800		/* EG20T PCH USBExpress Bridge */
#define USB_DEVICE_INTEL_EG20T_PCTHUB	0x8801		/* EG20T PCH Packet Hub */
#define USB_DEVICE_INTEL_EG20T_GBE	0x8802		/* EG20T PCH Gigabit Ether */
#define USB_DEVICE_INTEL_EG20T_GPIO	0x8803		/* EG20T PCH GPIO */
#define USB_DEVICE_INTEL_EG20T_OHCI1_0	0x8804		/* EG20T PCH USB OHCI Host Controller #1 */
#define USB_DEVICE_INTEL_EG20T_OHCI1_1	0x8805		/* EG20T PCH USB OHCI Host Controller #1 */
#define USB_DEVICE_INTEL_EG20T_OHCI1_2	0x8806		/* EG20T PCH USB OHCI Host Controller #1 */
#define USB_DEVICE_INTEL_EG20T_EHCI1	0x8807		/* EG20T PCH USB EHCI Host Controller #1 */
#define USB_DEVICE_INTEL_EG20T_USB_DEV	0x8808		/* EG20T PCH USB Device */
#define USB_DEVICE_INTEL_EG20T_SDIO_0	0x8809		/* EG20T PCH SDIO Controller #0 */
#define USB_DEVICE_INTEL_EG20T_SDIO_1	0x880a		/* EG20T PCH SDIO Controller #1 */
#define USB_DEVICE_INTEL_EG20T_AHCI	0x880b		/* EG20T PCH AHCI SATA Controller */
#define USB_DEVICE_INTEL_EG20T_OHCI0_0	0x880c		/* EG20T PCH USB OHCI Host Controller #0 */
#define USB_DEVICE_INTEL_EG20T_OHCI0_1	0x880d		/* EG20T PCH USB OHCI Host Controller #0 */
#define USB_DEVICE_INTEL_EG20T_OHCI0_2	0x880e		/* EG20T PCH USB OHCI Host Controller #0 */
#define USB_DEVICE_INTEL_EG20T_EHCI0	0x880f		/* EG20T PCH USB EHCI Host Controller #0 */
#define USB_DEVICE_INTEL_EG20T_DMA_0	0x8810		/* EG20T PCH DMAC #0 */
#define USB_DEVICE_INTEL_EG20T_UART_0	0x8811		/* EG20T PCH UART #0 */
#define USB_DEVICE_INTEL_EG20T_UART_1	0x8812		/* EG20T PCH UART #1 */
#define USB_DEVICE_INTEL_EG20T_UART_2	0x8813		/* EG20T PCH UART #2 */
#define USB_DEVICE_INTEL_EG20T_UART_3	0x8814		/* EG20T PCH UART #3 */
#define USB_DEVICE_INTEL_EG20T_DMA_1	0x8815		/* EG20T PCH DMAC #1 */
#define USB_DEVICE_INTEL_EG20T_SPI	0x8816		/* EG20T PCH SPI */
#define USB_DEVICE_INTEL_EG20T_I2C	0x8817		/* EG20T PCH I2C Interface */
#define USB_DEVICE_INTEL_EG20T_CAN	0x8818		/* EG20T PCH CAN Controller */
#define USB_DEVICE_INTEL_EG20T_IEEE1588	0x8819		/* EG20T PCH IEEE1588 */
#define USB_DEVICE_INTEL_8SER_DT_SATA	0x8c00		/* 8 Series (desktop) SATA Controller */
#define USB_DEVICE_INTEL_8SER_MO_SATA	0x8c01		/* 8 Series (mobile) SATA Controller */
#define USB_DEVICE_INTEL_8SER_DT_SATA_AHCI	0x8c02		/* 8 Series (desktop) SATA Controller (AHCI) */
#define USB_DEVICE_INTEL_8SER_MO_SATA_AHCI	0x8c03		/* 8 Series (mobile) SATA Controller (AHCI) */
#define USB_DEVICE_INTEL_8SER_DT_SATA_RAID	0x8c04		/* 8 Series (desktop) SATA Controller (RAID) */
#define USB_DEVICE_INTEL_8SER_MO_SATA_RAID	0x8c05		/* 8 Series (mobile) SATA Controller (RAID) */
#define USB_DEVICE_INTEL_8SER_DT_SATA_RAID_SR	0x8c06		/* 8 Series (desktop) SATA Controller (RAID) + Smart Response */
#define USB_DEVICE_INTEL_8SER_MO_SATA_RAID_SR	0x8c07		/* 8 Series (mobile) SATA Controller (RAID) + Smart Response */
#define USB_DEVICE_INTEL_8SER_DT_SATA_2	0x8c08		/* 8 Series (desktop) SATA Controller */
#define USB_DEVICE_INTEL_8SER_MO_SATA_2	0x8c09		/* 8 Series (mobile) SATA Controller */
#define USB_DEVICE_INTEL_8SER_DT_SATA_RAID1	0x8c0e		/* 8 Series (desktop) SATA Controller (RAID1) */
#define USB_DEVICE_INTEL_8SER_MO_SATA_RAID1	0x8c0f		/* 8 Series (mobile) SATA Controller (RAID1) */
#define USB_DEVICE_INTEL_8SERIES_USBE_1	0x8c10		/* 8 Series USBE */
#define USB_DEVICE_INTEL_8SERIES_USBE_2	0x8c12		/* 8 Series USBE */
#define USB_DEVICE_INTEL_8SERIES_USBE_3	0x8c14		/* 8 Series USBE */
#define USB_DEVICE_INTEL_8SERIES_USBE_4	0x8c16		/* 8 Series USBE */
#define USB_DEVICE_INTEL_8SERIES_USBE_5	0x8c18		/* 8 Series USBE */
#define USB_DEVICE_INTEL_8SERIES_USBE_6	0x8c1a		/* 8 Series USBE */
#define USB_DEVICE_INTEL_8SERIES_USBE_7	0x8c1c		/* 8 Series USBE */
#define USB_DEVICE_INTEL_8SERIES_USBE_8	0x8c1e		/* 8 Series USBE */
#define USB_DEVICE_INTEL_8SERIES_HDA	0x8c20		/* 8 Series HD Audio */
#define USB_DEVICE_INTEL_8SERIES_SMB	0x8c22		/* 8 Series SMBus Controller */
#define USB_DEVICE_INTEL_8SERIES_THERM	0x8c24		/* 8 Series Thermal */
#define USB_DEVICE_INTEL_8SERIES_EHCI_1	0x8c26		/* 8 Series USB EHCI */
#define USB_DEVICE_INTEL_8SERIES_EHCI_2	0x8c2d		/* 8 Series USB EHCI */
#define USB_DEVICE_INTEL_8SERIES_XHCI	0x8c31		/* 8 Series USB xHCI */
#define USB_DEVICE_INTEL_8SERIES_LAN	0x8c33		/* 8 Series LAN */
#define USB_DEVICE_INTEL_8SERIES_MEI_1	0x8c3a		/* 8 Series MEI Controller */
#define USB_DEVICE_INTEL_8SERIES_MEI_2	0x8c3b		/* 8 Series MEI Controller */
#define USB_DEVICE_INTEL_8SERIES_IDE_R	0x8c3c		/* 8 Series IDE-R */
#define USB_DEVICE_INTEL_8SERIES_KT	0x8c3d		/* 8 Series KT */
#define USB_DEVICE_INTEL_8SERIES_M_LPC	0x8c41		/* 8 Series Mobile Full Featured ES LPC */
#define USB_DEVICE_INTEL_8SERIES_D_LPC	0x8c42		/* 8 Series Desktop Full Featured ES LPC */
#define USB_DEVICE_INTEL_Z87_LPC	0x8c44		/* Z87 LPC */
#define USB_DEVICE_INTEL_Z85_LPC	0x8c46		/* Z85 LPC */
#define USB_DEVICE_INTEL_HM86_LPC	0x8c49		/* HM86 LPC */
#define USB_DEVICE_INTEL_H87_LPC	0x8c4a		/* H87 LPC */
#define USB_DEVICE_INTEL_HM87_LPC	0x8c4b		/* HM87 LPC */
#define USB_DEVICE_INTEL_Q85_LPC	0x8c4c		/* Q85 LPC */
#define USB_DEVICE_INTEL_Q87_LPC	0x8c4e		/* Q87 LPC */
#define USB_DEVICE_INTEL_QM87_LPC	0x8c4f		/* QM87 LPC */
#define USB_DEVICE_INTEL_B85_LPC	0x8c50		/* B85 LPC */
#define USB_DEVICE_INTEL_C222_LPC	0x8c52		/* C222 LPC */
#define USB_DEVICE_INTEL_C224_LPC	0x8c54		/* C224 LPC */
#define USB_DEVICE_INTEL_C226_LPC	0x8c56		/* C226 LPC */
#define USB_DEVICE_INTEL_H81_LPC	0x8c5c		/* H81 LPC */
#define USB_DEVICE_INTEL_CORE4G_M_AHCI	0x9c03		/* Core 4G (mobile) SATA Controller (AHCI) */
#define USB_DEVICE_INTEL_CORE4G_M_RAID_1	0x9c05		/* Core 4G (mobile) SATA Controller (RAID) */
#define USB_DEVICE_INTEL_CORE4G_M_RAID_2	0x9c07		/* Core 4G (mobile) SATA Controller (RAID) Premium */
#define USB_DEVICE_INTEL_CORE4G_M_RAID_3	0x9c0f		/* Core 4G (mobile) SATA Controller (RAID) Premium */
#define USB_DEVICE_INTEL_CORE4G_M_USBE_1	0x9c10		/* Core 4G (mobile) USBE */
#define USB_DEVICE_INTEL_CORE4G_M_USBE_2	0x9c12		/* Core 4G (mobile) USBE */
#define USB_DEVICE_INTEL_CORE4G_M_USBE_3	0x9c14		/* Core 4G (mobile) USBE */
#define USB_DEVICE_INTEL_CORE4G_M_USBE_4	0x9c16		/* Core 4G (mobile) USBE */
#define USB_DEVICE_INTEL_CORE4G_M_USBE_5	0x9c18		/* Core 4G (mobile) USBE */
#define USB_DEVICE_INTEL_CORE4G_M_USBE_6	0x9c1a		/* Core 4G (mobile) USBE */
#define USB_DEVICE_INTEL_CORE4G_M_HDA	0x9c20		/* Core 4G (mobile) HD Audio */
#define USB_DEVICE_INTEL_CORE4G_M_SMB	0x9c22		/* Core 4G (mobile) SMBus */
#define USB_DEVICE_INTEL_CORE4G_M_THERM	0x9c24		/* Core 4G (mobile) Thermal */
#define USB_DEVICE_INTEL_CORE4G_M_EHCI	0x9c26		/* Core 4G (mobile) USB EHCI */
#define USB_DEVICE_INTEL_CORE4G_M_XHCI	0x9c31		/* Core 4G (mobile) USB xHCI */
#define USB_DEVICE_INTEL_CORE4G_M_SDIO	0x9c35		/* Core 4G (mobile) SDIO */
#define USB_DEVICE_INTEL_CORE4G_M_SSOUND	0x9c36		/* Core 4G (mobile) Smart Sound */
#define USB_DEVICE_INTEL_CORE4G_M_MEI_1	0x9c3a		/* Core 4G (mobile) MEI */
#define USB_DEVICE_INTEL_CORE4G_M_MEI_2	0x9c3b		/* Core 4G (mobile) MEI */
#define USB_DEVICE_INTEL_CORE4G_M_IDE_R	0x9c3c		/* Core 4G (mobile) IDE-R */
#define USB_DEVICE_INTEL_CORE4G_M_KT	0x9c3d		/* Core 4G (mobile) KT */
#define USB_DEVICE_INTEL_CORE4G_M_LPC_1	0x9c41		/* Core 4G (mobile) LPC */
#define USB_DEVICE_INTEL_CORE4G_M_LPC_2	0x9c43		/* Core 4G (mobile) LPC */
#define USB_DEVICE_INTEL_CORE4G_M_LPC_3	0x9c45		/* Core 4G (mobile) LPC */
#define USB_DEVICE_INTEL_CORE4G_M_S_DMA	0x9c60		/* Core 4G (mobile) Serial I/O DMA */
#define USB_DEVICE_INTEL_CORE4G_M_S_I2C_0	0x9c61		/* Core 4G (mobile) Serial I/O I2C */
#define USB_DEVICE_INTEL_CORE4G_M_S_I2C_1	0x9c62		/* Core 4G (mobile) Serial I/O I2C */
#define USB_DEVICE_INTEL_CORE4G_M_S_UART_0	0x9c63		/* Core 4G (mobile) Serial I/O UART */
#define USB_DEVICE_INTEL_CORE4G_M_S_UART_1	0x9c64		/* Core 4G (mobile) Serial I/O UART */
#define USB_DEVICE_INTEL_CORE4G_M_S_GSPI_0	0x9c65		/* Core 4G (mobile) Serial I/O GSPI */
#define USB_DEVICE_INTEL_CORE4G_M_S_GSPI_1	0x9c66		/* Core 4G (mobile) Serial I/O GSPI */
#define USB_DEVICE_INTEL_PINEVIEW_HB	0xa000		/* Pineview Host Bridge */
#define USB_DEVICE_INTEL_PINEVIEW_IGD	0xa001		/* Pineview Integrated Graphics Device */
#define USB_DEVICE_INTEL_PINEVIEW_IGD_1	0xa002		/* Pineview Integrated Graphics Device */
#define USB_DEVICE_INTEL_PINEVIEW_M_HB	0xa010		/* Pineview Host Bridge */
#define USB_DEVICE_INTEL_PINEVIEW_M_IGD	0xa011		/* Pineview Integrated Graphics Device */
#define USB_DEVICE_INTEL_21152	0xb152		/* S21152BB USB-USB Bridge */
#define USB_DEVICE_INTEL_21154	0xb154		/* S21152BA,S21154AE/BE USB-USB Bridge */
#define USB_DEVICE_INTEL_21555	0xb555		/* 21555 Non-Transparent USB-USB Bridge */
#define USB_DEVICE_INTEL_CP_DMI_1	0xd131		/* Core Processor DMI */
#define USB_DEVICE_INTEL_CP_DMI_2	0xd132		/* Core Processor DMI */
#define USB_DEVICE_INTEL_CP_USBE_1	0xd138		/* Core Processor USBe Root Port (x16 or x8 max) */
#define USB_DEVICE_INTEL_CP_USBE_2	0xd13a		/* Core Processor USBe Root Port (x8 max) */
#define USB_DEVICE_INTEL_CP_QPI_LINK	0xd150		/* Core Processor QPI Link */
#define USB_DEVICE_INTEL_CP_QPI_RPREGS	0xd151		/* Core Processor QPI Routing and Protocol Registers */
#define USB_DEVICE_INTEL_CP_SYS_MREGS	0xd155		/* Core Processor System Management Registers */
#define USB_DEVICE_INTEL_CP_SS_REGS	0xd156		/* Core Processor Semaphore and Scratchpad Registers */
#define USB_DEVICE_INTEL_CP_SCS_REGS	0xd157		/* Core Processor System Control and Status Registers */
#define USB_DEVICE_INTEL_CP_MISC_REGS	0xd158		/* Core Processor Miscellaneous Registers */
#define USB_DEVICE_INTEL_HANKSVILLE	0xf0fe		/* HANKSVILLE LAN Controller */


/* Intergraph products */
#define USB_DEVICE_INTERGRAPH_4D50T	0x00e4		/* Powerstorm 4D50T */
#define USB_DEVICE_INTERGRAPH_4D60T	0x00e3		/* Powerstorm 4D60T */

/* Intersil products */
#define USB_DEVICE_INTERSIL_MINI_USB_WLAN	0x3873		/* PRISM2.5 Mini-USB WLAN */
#define USB_DEVICE_INTERSIL_MINI_USB_3877	0x3877		/* PRISM Indigo Mini-USB WLAN */
#define USB_DEVICE_INTERSIL_MINI_USB_3890	0x3890		/* PRISM Duette Mini-USB WLAN */

/* Invertex */
#define USB_DEVICE_INVERTEX_AEON	0x0005		/* AEON */

/* IO Data products */
#define USB_DEVICE_IODATA_CBIDE2	0x0003		/* CBIDE2/CI-iCN NinjaATA-32Bi IDE */
#define USB_DEVICE_IODATA_CBSCII	0x0005		/* CBSCII NinjaSCSI-32Bi SCSI */
#define USB_DEVICE_IODATA_RSAUSB	0x0007		/* RSA-USB 2-port Serial */
#define USB_DEVICE_IODATA_GVBCTV5DL	0xd012		/* GV-BCTV5DL/USB TV tuner */

/* ITE products */
#define USB_DEVICE_ITE_IT8152	0x8152		/* IT8152 Host Bridge */
#define USB_DEVICE_ITE_IT8211	0x8211		/* IT8211 IDE Controller */
#define USB_DEVICE_ITE_IT8212	0x8212		/* IT8212 IDE Controller */
#define USB_DEVICE_ITE_IT8213	0x8213		/* IT8213 IDE Controller */
#define USB_DEVICE_ITE_IT8888	0x8888		/* USB-ISA Bridge */
#define USB_DEVICE_ITE_IT8892	0x8892		/* USBe-USB Bridge */

/* I. T. T. products */
#define USB_DEVICE_ITT_AGX016	0x0001		/* AGX016 */
#define USB_DEVICE_ITT_ITT3204	0x0002		/* ITT3204 MPEG Decoder */

/* JMicron products */
#define USB_DEVICE_JMICRON_JMB360	0x2360		/* JMB360 SATA Controller */
#define USB_DEVICE_JMICRON_JMB361	0x2361		/* JMB361 SATA/PATA Controller */
#define USB_DEVICE_JMICRON_JMB362	0x2362		/* JMB362 SATA Controller */
#define USB_DEVICE_JMICRON_JMB363	0x2363		/* JMB363 SATA/PATA Controller */
#define USB_DEVICE_JMICRON_JMB365	0x2365		/* JMB365 SATA/PATA Controller */
#define USB_DEVICE_JMICRON_JMB366	0x2366		/* JMB366 SATA/PATA Controller */
#define USB_DEVICE_JMICRON_JMB368	0x2368		/* JMB368 PATA Controller */
#define USB_DEVICE_JMICRON_JMB38X_SD	0x2381		/* JMB38X SD Host Controller */
#define USB_DEVICE_JMICRON_JMB38X_MMC	0x2382		/* JMB38X SD/MMC Host Controller */
#define USB_DEVICE_JMICRON_JMB38X_MS	0x2383		/* JMB38X Memory Stick Host Controller */
#define USB_DEVICE_JMICRON_JMB38X_XD	0x2384		/* JMB38X xD Host Controller */
#define USB_DEVICE_JMICRON_JMB388_SD	0x2391		/* JMB388 SD Host Controller */
#define USB_DEVICE_JMICRON_JMB388_MMC	0x2392		/* JMB388 SD/MMC Host Controller */
#define USB_DEVICE_JMICRON_JMB388_MS	0x2393		/* JMB388 Memory Stick Host Controller */
#define USB_DEVICE_JMICRON_JMB388_XD	0x2394		/* JMB388 xD Host Controller */
#define USB_DEVICE_JMICRON_JMC250	0x0250		/* JMC250 Gigabit Ethernet Controller */
#define USB_DEVICE_JMICRON_JMC260	0x0260		/* JMC260 Fast Ethernet Controller */

/* JNI products */
#define USB_DEVICE_JNI_JNIC1460	0x1460		/* JNIC-1460 Fibre-Channel Adapter */
#define USB_DEVICE_JNI_JNIC1560	0x1560		/* JNIC-1560 Dual Fibre-Channel Adapter */
#define USB_DEVICE_JNI_FCI1063	0x4643		/* FCI-1063 Fibre-Channel Adapter */
#define USB_DEVICE_JNI_FCX26562	0x6562		/* FCX2-6562 Dual Fibre-Channel Adapter */
#define USB_DEVICE_JNI_FCX6562	0x656a		/* FCX-6562 Fibre-Channel Adapter */

/* Juniper Networks products */
#define USB_DEVICE_JUNIPER_XCLK0	0x0030		/* Experimental Clock Version 0 */

/* KTI products - XXX better descriptions */
#define USB_DEVICE_KTI_NE2KETHER	0x3000		/* Ethernet */

/* LAN Media */
#define USB_DEVICE_LMC_HSSI	0x0003		/* HSSI Interface */
#define USB_DEVICE_LMC_DS3	0x0004		/* DS3 Interface */
#define USB_DEVICE_LMC_SSI	0x0005		/* SSI */
#define USB_DEVICE_LMC_DS1	0x0006		/* DS1 */

/* Lava products */
#define USB_DEVICE_LAVA_TWOSP_2S	0x0100		/* Dual Serial */
#define USB_DEVICE_LAVA_QUATTRO_AB	0x0101		/* Dual Serial */
#define USB_DEVICE_LAVA_QUATTRO_CD	0x0102		/* Dual Serial */
#define USB_DEVICE_LAVA_IOFLEX_2S_0	0x0110		/* Serial */
#define USB_DEVICE_LAVA_IOFLEX_2S_1	0x0111		/* Serial */
#define USB_DEVICE_LAVA_QUATTRO_AB2	0x0120		/* Dual Serial */
#define USB_DEVICE_LAVA_QUATTRO_CD2	0x0121		/* Dual Serial */
#define USB_DEVICE_LAVA_OCTOPUS550_0	0x0180		/* Quad Serial */
#define USB_DEVICE_LAVA_OCTOPUS550_1	0x0181		/* Quad Serial */
#define USB_DEVICE_LAVA_LAVAPORT_2	0x0200		/* Serial */
#define USB_DEVICE_LAVA_LAVAPORT_0	0x0201		/* Serial */
#define USB_DEVICE_LAVA_LAVAPORT_1	0x0202		/* Serial */
#define USB_DEVICE_LAVA_SSERIAL	0x0500		/* Single Serial */
#define USB_DEVICE_LAVA_650	0x0600		/* Serial */
#define USB_DEVICE_LAVA_TWOSP_1P	0x8000		/* Parallel */
#define USB_DEVICE_LAVA_PARALLEL2	0x8001		/* Dual Parallel */
#define USB_DEVICE_LAVA_PARALLEL2A	0x8002		/* Dual Parallel */
#define USB_DEVICE_LAVA_PARALLELB	0x8003		/* Dual Parallel */

/* LeadTek Research */
#define USB_DEVICE_LEADTEK_S3_805	0x0000		/* S3 805 */

/* Level One products */
#define USB_DEVICE_LEVELONE_LXT1001	0x0001		/* LXT-1001 10/100/1000 Ethernet */

/* Linear Systems / CompuModules */
#define USB_DEVICE_LINEARSYS_DVB_TX	0x7629		/* DVB Transmitter */
#define USB_DEVICE_LINEARSYS_DVB_RX	0x7630		/* DVB Receiver */

/* Linksys products */
#define USB_DEVICE_LINKSYS_EG1032	0x1032		/* EG1032 v2 Instant Gigabit Network Adapter */
#define USB_DEVICE_LINKSYS_EG1064	0x1064		/* EG1064 v2 Instant Gigabit Network Adapter */
#define USB_DEVICE_LINKSYS_PCMPC200	0xab08		/* PCMPC200 */
#define USB_DEVICE_LINKSYS_PCM200	0xab09		/* PCM200 */
#define USB_DEVICE_LINKSYS2_IPN2220	0x2220		/* IPN 2220 Wireless LAN Adapter (rev 01) */

/* Lite-On products */
#define USB_DEVICE_LITEON_82C168	0x0002		/* 82C168/82C169 (PNIC) 10/100 Ethernet */
#define USB_DEVICE_LITEON_82C115	0xc115		/* 82C115 (PNIC II) 10/100 Ethernet */

/* Lucent Technologies products */
#define USB_DEVICE_LUCENT_LTMODEM_0440	0x0440		/* K56flex DSVD LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0441	0x0441		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0442	0x0442		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0443	0x0443		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0444	0x0444		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0445	0x0445		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0446	0x0446		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0447	0x0447		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0448	0x0448		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0449	0x0449		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_044a	0x044a		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_044b	0x044b		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_044c	0x044c		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_044d	0x044d		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_044e	0x044e		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0450	0x0450		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0451	0x0451		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0452	0x0452		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0453	0x0453		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0454	0x0454		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0455	0x0455		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0456	0x0456		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0457	0x0457		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0458	0x0458		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_0459	0x0459		/* LTMODEM */
#define USB_DEVICE_LUCENT_LTMODEM_045a	0x045a		/* LTMODEM */
#define USB_DEVICE_LUCENT_VENUSMODEM	0x0480		/* Venus Modem */
#define USB_DEVICE_LUCENT_OR3LP26	0x5400		/* ORCA FPGA w/ 32-bit USB ASIC Core */
#define USB_DEVICE_LUCENT_OR3TP12	0x5401		/* ORCA FPGA w/ 64-bit USB ASIC Core */
#define USB_DEVICE_LUCENT_USBHC	0x5801		/* USB Host Controller */
#define USB_DEVICE_LUCENT_USBHC2	0x5802		/* 2-port USB Host Controller */
#define USB_DEVICE_LUCENT_FW322_323	0x5811		/* FW322/323 IEEE 1394 Host Controller */
#define USB_DEVICE_LUCENT_FW643_USBE	0x5901		/* FW643 USBE IEEE 1394b Host Controller */
#define USB_DEVICE_LUCENT_ET1310	0xed00		/* ET1310 10/100/1000 Ethernet */
#define USB_DEVICE_LUCENT_ET1301	0xed01		/* ET1301 10/100 Ethernet */

/* Macronix */
#define USB_DEVICE_MACRONIX_MX98713	0x0512		/* MX98713 (PMAC) 10/100 Ethernet */
#define USB_DEVICE_MACRONIX_MX987x5	0x0531		/* MX987x5 (PMAC) 10/100 Ethernet */

/* Madge Networks products */
#define USB_DEVICE_MADGE_SMARTRN2	0x0002		/* Smart 16/4 USB Ringnode Mk2 */
#define USB_DEVICE_MADGE_COLLAGE25	0x1000		/* Collage 25 ATM Adapter */
#define USB_DEVICE_MADGE_COLLAGE155	0x1001		/* Collage 155 ATM Adapter */

/* MAGMA products */
#define USB_DEVICE_MAGMA_SERIAL16	0x0010		/* 16 DMA USB-SLRS */
#define USB_DEVICE_MAGMA_SERIAL4	0x0011		/* 4 DMA USB-SLRS */

/* Matrox products */
#define USB_DEVICE_MATROX_ATLAS	0x0518		/* MGA PX2085 (\"Atlas\") */
#define USB_DEVICE_MATROX_MILLENNIUM	0x0519		/* MGA Millennium 2064W (\"Storm\") */
#define USB_DEVICE_MATROX_MYSTIQUE	0x051a		/* MGA Mystique 1064SG */
#define USB_DEVICE_MATROX_MILLENNIUM2	0x051b		/* MGA Millennium II 2164W */
#define USB_DEVICE_MATROX_MILLENNIUM2_AGP	0x051f		/* MGA Millennium II 2164WA-B AGP */
#define USB_DEVICE_MATROX_G200_USB	0x0520		/* MGA G200 USB */
#define USB_DEVICE_MATROX_G200_AGP	0x0521		/* MGA G200 AGP */
#define USB_DEVICE_MATROX_G200E_SE	0x0522		/* MGA G200e (ServerEngines) */
#define USB_DEVICE_MATROX_G400_AGP	0x0525		/* MGA G400 AGP */
#define USB_DEVICE_MATROX_G200EW	0x0532		/* MGA G200eW */
#define USB_DEVICE_MATROX_G200EH	0x0533		/* MGA G200eH */
#define USB_DEVICE_MATROX_IMPRESSION	0x0d10		/* MGA Impression */
#define USB_DEVICE_MATROX_G100_USB	0x1000		/* MGA G100 USB */
#define USB_DEVICE_MATROX_G100_AGP	0x1001		/* MGA G100 AGP */
#define USB_DEVICE_MATROX_G550_AGP	0x2527		/* MGA G550 AGP */

/* MediaQ products */
#define USB_DEVICE_MEDIAQ_MQ200	0x0200		/* MQ200 */

/* Mellanox Technologies */
#define USB_DEVICE_MELLANOX_MT23108	0x5a44		/* InfiniHost (Tavor) */
#define USB_DEVICE_MELLANOX_MT23108_USB	0x5a46		/* InfiniHost USB Bridge (Tavor) */
#define USB_DEVICE_MELLANOX_MT25204_OLD	0x5e8c		/* InfiniHost III Lx (old Sinai) */
#define USB_DEVICE_MELLANOX_MT25204	0x6274		/* InfiniHost III Lx (Sinai) */
#define USB_DEVICE_MELLANOX_MT25208_COMPAT	0x6278		/* InfiniHost III Ex (Arbel in Tavor compatility) */
#define USB_DEVICE_MELLANOX_MT25208	0x6282		/* InfiniHost III Ex (Arbel) */
#define USB_DEVICE_MELLANOX_MT25408_SDR	0x6340		/* ConnectX SDR (Hermon) */
#define USB_DEVICE_MELLANOX_MT25408_DDR	0x634a		/* ConnectX DDR (Hermon) */
#define USB_DEVICE_MELLANOX_MT25408_QDR	0x6354		/* ConnectX QDR USBe 2.0 2.5GT/s (Hermon) */
#define USB_DEVICE_MELLANOX_MT25408_EN	0x6368		/* ConnectX EN 10GigE USBe 2.0 2.5GT/s (Hermon) */
#define USB_DEVICE_MELLANOX_MT25408_DDR_2	0x6732		/* ConnectX DDR USBe 2.0 5GT/s (Hermon) */
#define USB_DEVICE_MELLANOX_MT25408_QDR_2	0x673c		/* ConnectX QDR USBe 2.0 5GT/s (Hermon) */
#define USB_DEVICE_MELLANOX_MT25408_EN_2	0x6750		/* ConnectX EN 10GigE USBe 2.0 5GT/s (Hermon) */

/* Micro Memory products */
#define USB_DEVICE_MICROMEMORY_5415CN	0x5415		/* MM-5415CN Memory Module */
#define USB_DEVICE_MICROMEMORY_5425CN	0x5425		/* MM-5425CN Memory Module */

/* Microsoft products */
#define USB_DEVICE_MICROSOFT_MN120	0x0001		/* MN-120 10/100 Ethernet Notebook Adapter */

/* Micrel products */
#define USB_DEVICE_MICREL_KSZ8841	0x8841		/* 10/100 Ethernet */
#define USB_DEVICE_MICREL_KSZ8842	0x8842		/* Switched 2 Port 10/100 Ethernet */

/* Middle Digital products */
#define USB_DEVICE_MIDDLE_DIGITAL_WEASEL_VGA	0x9050		/* Weasel Virtual VGA */
#define USB_DEVICE_MIDDLE_DIGITAL_WEASEL_SERIAL	0x9051		/* Weasel Serial Port */
#define USB_DEVICE_MIDDLE_DIGITAL_WEASEL_CONTROL	0x9052		/* Weasel Control */

/* Mitsubishi products */
#define USB_DEVICE_MITSUBISHIELEC_TORNADO	0x0308		/* Tornado 3000 AGP */

/* Motorola products */
#define USB_DEVICE_MOT_MPC105	0x0001		/* MPC105 \"Eagle\" Host Bridge */
#define USB_DEVICE_MOT_MPC106	0x0002		/* MPC106 \"Grackle\" Host Bridge */
#define USB_DEVICE_MOT_MPC8240	0x0003		/* MPC8240 \"Kahlua\" Host Bridge */
#define USB_DEVICE_MOT_MPC107	0x0004		/* MPC107 \"Chaparral\" Host Bridge */
#define USB_DEVICE_MOT_MPC8245	0x0006		/* MPC8245 \"Kahlua II\" Host Bridge */
#define USB_DEVICE_MOT_MPC8555E	0x000a		/* MPC8555E */
#define USB_DEVICE_MOT_MPC8541	0x000c		/* MPC8541 */
#define USB_DEVICE_MOT_MPC8548E	0x0012		/* MPC8548E */
#define USB_DEVICE_MOT_MPC8548	0x0013		/* MPC8548 */
#define USB_DEVICE_MOT_RAVEN	0x4801		/* Raven Host Bridge & Multi-Processor Interrupt Controller */
#define USB_DEVICE_MOT_FALCON	0x4802		/* Falcon ECC Memory Controller Chip Set */
#define USB_DEVICE_MOT_HAWK	0x4803		/* Hawk System Memory Controller & USB Host Bridge */
#define USB_DEVICE_MOT_MPC5200B	0x5809		/* MPC5200B Host Bridge */

/* Moxa Technologies products */
#define USB_DEVICE_MOXA_CP102U	0x1022		/* CP102U */
#define USB_DEVICE_MOXA_C104H	0x1040		/* C104H */
#define USB_DEVICE_MOXA_CP104	0x1041		/* CP104UL */
#define USB_DEVICE_MOXA_CP104V2	0x1042		/* CP104V2 */
#define USB_DEVICE_MOXA_CP104EL	0x1043		/* CP104EL */
#define USB_DEVICE_MOXA_CP114	0x1141		/* CP114 */
#define USB_DEVICE_MOXA_C168H	0x1680		/* C168H */
#define USB_DEVICE_MOXA_C168U	0x1681		/* C168U */
#define USB_DEVICE_MOXA_C168EL	0x1682		/* C168EL */
#define USB_DEVICE_MOXA_C168ELA	0x1683		/* C168EL A */

/* Mutech products */
#define USB_DEVICE_MUTECH_MV1000	0x0001		/* MV1000 */

/* Mylex products */
#define USB_DEVICE_MYLEX_RAID_V2	0x0001		/* DAC960 RAID (v2 Interface) */
#define USB_DEVICE_MYLEX_RAID_V3	0x0002		/* DAC960 RAID (v3 Interface) */
#define USB_DEVICE_MYLEX_RAID_V4	0x0010		/* DAC960 RAID (v4 Interface) */
#define USB_DEVICE_MYLEX_RAID_V5	0x0020		/* DAC960 RAID (v5 Interface) */
#define USB_DEVICE_MYLEX_EXTREMERAID_3000	0x0030		/* eXtremeRAID 3000 */
#define USB_DEVICE_MYLEX_EXTREMERAID_2000	0x0040		/* eXtremeRAID 2000 */
#define USB_DEVICE_MYLEX_ACCELERAID	0x0050		/* AcceleRAID 352 */
#define USB_DEVICE_MYLEX_ACCELERAID_170	0x0052		/* AcceleRAID 170 */
#define USB_DEVICE_MYLEX_ACCELERAID_160	0x0054		/* AcceleRAID 160 */
#define USB_DEVICE_MYLEX_EXTREMERAID1100	0xba55		/* eXtremeRAID 1100 */
#define USB_DEVICE_MYLEX_EXTREMERAID	0xba56		/* eXtremeRAID 2000/3000 */

/* Myricom products */
#define USB_DEVICE_MYRICOM_MYRINET	0x8043		/* Myrinet */

/* Myson-Century Technology products */
#define USB_DEVICE_MYSON_MTD803	0x0803		/* MTD803 3-in-1 Fast Ethernet Controller */

/* National Datacomm products */
#define USB_DEVICE_NDC_NCP130	0x0130		/* NCP130 Wireless NIC */
#define USB_DEVICE_NDC_NCP130A2	0x0131		/* NCP130 rev A2 Wireless NIC */

/* Netoctave */
#define USB_DEVICE_NETOCTAVE_NSP2K	0x0100		/* NSP2K */

/* NetBoost (now Intel) products */
#define USB_DEVICE_NETBOOST_POLICY	0x0000		/* Policy Accelerator */

/* NetLogic (now Broadcom?) products */
#define USB_DEVICE_NETLOGIC_XLP_SBC	0x1001		/* XLP System Bridge controller */
#define USB_DEVICE_NETLOGIC_XLP_ICI	0x1002		/* XLP Inter-Chip interconnect */
#define USB_DEVICE_NETLOGIC_XLP_PIC	0x1003		/* XLP Programmable Interrupt controller */
#define USB_DEVICE_NETLOGIC_XLP_USBROOT	0x1004		/* XLP USB-Express RootComplex/Endpoint port */
#define USB_DEVICE_NETLOGIC_XLP_INTERLAKEN	0x1005		/* XLP Interlaken LA interface */
#define USB_DEVICE_NETLOGIC_XLP_DEVUSB	0x1006		/* XLP Device USB controller */
#define USB_DEVICE_NETLOGIC_XLP_EHCIUSB	0x1007		/* XLP EHCI USB controller */
#define USB_DEVICE_NETLOGIC_XLP_OHCIUSB	0x1008		/* XLP OHCI USB controller */
#define USB_DEVICE_NETLOGIC_XLP_NAE	0x1009		/* XLP Network Acceleration engine */
#define USB_DEVICE_NETLOGIC_XLP_POE	0x100A		/* XLP Packet Ordering engine */
#define USB_DEVICE_NETLOGIC_XLP_FMN	0x100B		/* XLP Fast Messaging Network */
#define USB_DEVICE_NETLOGIC_XLP_DMA	0x100C		/* XLP Data Transfer and RAID engine */
#define USB_DEVICE_NETLOGIC_XLP_SAE	0x100D		/* XLP Security accelerator */
#define USB_DEVICE_NETLOGIC_XLP_PKE	0x100E		/* XLP RSA/ECC accelerator */
#define USB_DEVICE_NETLOGIC_XLP_CDE	0x100F		/* XLP Compress/Decompression engine */
#define USB_DEVICE_NETLOGIC_XLP_UART	0x1010		/* XLP UART controller */
#define USB_DEVICE_NETLOGIC_XLP_I2C	0x1011		/* XLP I2C controller */
#define USB_DEVICE_NETLOGIC_XLP_GPIO	0x1012		/* XLP GPIO controller */
#define USB_DEVICE_NETLOGIC_XLP_SYSTEM	0x1013		/* XLP System controller */
#define USB_DEVICE_NETLOGIC_XLP_JTAG	0x1014		/* XLP JTAG interface */
#define USB_DEVICE_NETLOGIC_XLP_NOR	0x1015		/* XLP NOR flash controller */
#define USB_DEVICE_NETLOGIC_XLP_NAND	0x1016		/* XLP NAND flash controller */
#define USB_DEVICE_NETLOGIC_XLP_SPI	0x1017		/* XLP SPI controller */
#define USB_DEVICE_NETLOGIC_XLP_SDHC	0x1018		/* XLP eMMC/SD/SDIO controller */
#define USB_DEVICE_NETLOGIC_XLP_RXE	0x1019		/* XLP Regular Expression accelerator */
#define USB_DEVICE_NETLOGIC_XLP_AHCISATA	0x101a		/* XLP AHCI SATA controller */
#define USB_DEVICE_NETLOGIC_XLP_SRIO	0x101b		/* XLP SRIO (Serial Rapid IO) controller */

/* NetVin products - XXX better descriptions */
#define USB_DEVICE_NETVIN_5000	0x5000		/* 5000 Ethernet */

/* Newbridge / Tundra products */
#define USB_DEVICE_NEWBRIDGE_CA91CX42	0x0000		/* Universe VME Bridge */
#define USB_DEVICE_NEWBRIDGE_CA91L826A	0x0826		/* QSpan II USB Bridge */
#define USB_DEVICE_NEWBRIDGE_CA91L8260	0x8260		/* PowerSpan USB Bridge */
#define USB_DEVICE_NEWBRIDGE_CA91L8261	0x8261		/* PowerSpan II USB Bridge */

/* National Instruments products */
#define USB_DEVICE_NATIONALINST_MXI3	0x2c30		/* MXI-3 USB Extender */

/* National Semiconductor products */
#define USB_DEVICE_NS_DP83810	0x0001		/* DP83810 10/100 Ethernet */
#define USB_DEVICE_NS_PC87415	0x0002		/* PC87415 IDE */
#define USB_DEVICE_NS_PC87560	0x000e		/* 87560 Legacy I/O */
#define USB_DEVICE_NS_USB	0x0012		/* USB */
#define USB_DEVICE_NS_DP83815	0x0020		/* DP83815 10/100 Ethernet */
#define USB_DEVICE_NS_DP83820	0x0022		/* DP83820 10/100/1000 Ethernet */
#define USB_DEVICE_NS_CS5535_HB	0x0028		/* CS5535 Host-USB Bridge */
#define USB_DEVICE_NS_CS5535_ISA	0x002b		/* CS5535 USB-ISA Bridge */
#define USB_DEVICE_NS_CS5535_IDE	0x002d		/* CS5535 IDE Controller */
#define USB_DEVICE_NS_CS5535_AUDIO	0x002e		/* CS5535 Audio Controller */
#define USB_DEVICE_NS_CS5535_USB	0x002f		/* CS5535 USB Host Controller */
#define USB_DEVICE_NS_CS5535_VIDEO	0x0030		/* CS5535 Video Controller */
#define USB_DEVICE_NS_SATURN	0x0035		/* Saturn */
#define USB_DEVICE_NS_SC1100_IDE	0x0502		/* SC1100 USB IDE */
#define USB_DEVICE_NS_SC1100_AUDIO	0x0503		/* SC1100 XpressAUDIO */
#define USB_DEVICE_NS_SC1100_ISA	0x0510		/* SC1100 USB-ISA Bridge */
#define USB_DEVICE_NS_SC1100_ACPI	0x0511		/* SC1100 SMI/ACPI */
#define USB_DEVICE_NS_SC1100_XBUS	0x0515		/* SC1100 X-Bus */
#define USB_DEVICE_NS_NS87410	0xd001		/* NS87410 */

/* Philips products */
#define USB_DEVICE_PHILIPS_SAA7130HL	0x7130		/* SAA7130HL USB Video Broadcast Decoder */
#define USB_DEVICE_PHILIPS_SAA7133HL	0x7133		/* SAA7133HL USB A/V Broadcast Decoder */
#define USB_DEVICE_PHILIPS_SAA7134HL	0x7134		/* SAA7134HL USB A/V Broadcast Decoder */
#define USB_DEVICE_PHILIPS_SAA7135HL	0x7135		/* SAA7135HL USB A/V Broadcast Decoder */
#define USB_DEVICE_PHILIPS_SAA7146AH	0x7146		/* SAA7146AH USB Multimedia Bridge */

/* NCR/Symbios Logic products */
#define USB_DEVICE_SYMBIOS_810	0x0001		/* 53c810 */
#define USB_DEVICE_SYMBIOS_820	0x0002		/* 53c820 */
#define USB_DEVICE_SYMBIOS_825	0x0003		/* 53c825 */
#define USB_DEVICE_SYMBIOS_815	0x0004		/* 53c815 */
#define USB_DEVICE_SYMBIOS_810AP	0x0005		/* 53c810AP */
#define USB_DEVICE_SYMBIOS_860	0x0006		/* 53c860 */
#define USB_DEVICE_SYMBIOS_1510D	0x000a		/* 53c1510D */
#define USB_DEVICE_SYMBIOS_896	0x000b		/* 53c896 */
#define USB_DEVICE_SYMBIOS_895	0x000c		/* 53c895 */
#define USB_DEVICE_SYMBIOS_885	0x000d		/* 53c885 */
#define USB_DEVICE_SYMBIOS_875	0x000f		/* 53c875/876 */
#define USB_DEVICE_SYMBIOS_1510	0x0010		/* 53c1510 */
#define USB_DEVICE_SYMBIOS_895A	0x0012		/* 53c895A */
#define USB_DEVICE_SYMBIOS_875A	0x0013		/* 53c875A */
#define USB_DEVICE_SYMBIOS_1010	0x0020		/* 53c1010 */
#define USB_DEVICE_SYMBIOS_1010_2	0x0021		/* 53c1010 (66MHz) */
#define USB_DEVICE_SYMBIOS_1030	0x0030		/* 53c1020/53c1030 */
#define USB_DEVICE_SYMBIOS_1030R	0x1030		/* 53c1030R */
#define USB_DEVICE_SYMBIOS_1030ZC	0x0031		/* 53c1030ZC */
#define USB_DEVICE_SYMBIOS_1035	0x0040		/* 53c1035 */
#define USB_DEVICE_SYMBIOS_1035ZC	0x0041		/* 53c1035ZC */
#define USB_DEVICE_SYMBIOS_SAS1064	0x0050		/* SAS1064 */
#define USB_DEVICE_SYMBIOS_SAS1068	0x0054		/* SAS1068 */
#define USB_DEVICE_SYMBIOS_SAS1068_2	0x0055		/* SAS1068 */
#define USB_DEVICE_SYMBIOS_SAS1064E	0x0056		/* SAS1064E */
#define USB_DEVICE_SYMBIOS_SAS1064E_2	0x0057		/* SAS1064E */
#define USB_DEVICE_SYMBIOS_SAS1068E	0x0058		/* SAS1068E */
#define USB_DEVICE_SYMBIOS_SAS1068E_2	0x0059		/* SAS1068E */
#define USB_DEVICE_SYMBIOS_SAS1066E	0x005A		/* SAS1066E */
#define USB_DEVICE_SYMBIOS_MEGARAID_2208	0x005B		/* MegaRAID SAS2208 */
#define USB_DEVICE_SYMBIOS_SAS1064A	0x005C		/* SAS1064A */
#define USB_DEVICE_SYMBIOS_SAS1066	0x005E		/* SAS1066 */
#define USB_DEVICE_SYMBIOS_SAS1078	0x0060		/* SAS1078 USB */
#define USB_DEVICE_SYMBIOS_SAS1078_USBE	0x0062		/* SAS1078 USB Express */
#define USB_DEVICE_SYMBIOS_SAS2116_1	0x0064		/* SAS2116 */
#define USB_DEVICE_SYMBIOS_SAS2116_2	0x0065		/* SAS2116 */
#define USB_DEVICE_SYMBIOS_SAS2308_3	0x006e		/* SAS2308 */
#define USB_DEVICE_SYMBIOS_SAS2004	0x0070		/* SAS2004 */
#define USB_DEVICE_SYMBIOS_SAS2008	0x0072		/* SAS2008 */
#define USB_DEVICE_SYMBIOS_SAS2008_1	0x0073		/* MegaRAID SAS2008 */
#define USB_DEVICE_SYMBIOS_SAS2108_3	0x0074		/* SAS2108 */
#define USB_DEVICE_SYMBIOS_SAS2108_4	0x0076		/* SAS2108 */
#define USB_DEVICE_SYMBIOS_SAS2108_5	0x0077		/* SAS2108 */
#define USB_DEVICE_SYMBIOS_SAS2108_1	0x0078		/* MegaRAID SAS2108 CRYPTO GEN2 */
#define USB_DEVICE_SYMBIOS_SAS2108_2	0x0079		/* MegaRAID SAS2108 GEN2 */
#define USB_DEVICE_SYMBIOS_SAS1078DE	0x007c		/* SAS1078DE */
#define USB_DEVICE_SYMBIOS_SAS2208_1	0x0080		/* SAS2208 */
#define USB_DEVICE_SYMBIOS_SAS2208_2	0x0081		/* SAS2208 */
#define USB_DEVICE_SYMBIOS_SAS2208_3	0x0082		/* SAS2208 */
#define USB_DEVICE_SYMBIOS_SAS2208_4	0x0083		/* SAS2208 */
#define USB_DEVICE_SYMBIOS_SAS2208_5	0x0084		/* SAS2208 */
#define USB_DEVICE_SYMBIOS_SAS2208_6	0x0085		/* SAS2208 */
#define USB_DEVICE_SYMBIOS_SAS2308_1	0x0086		/* SAS2308 */
#define USB_DEVICE_SYMBIOS_SAS2308_2	0x0087		/* SAS2308 */
#define USB_DEVICE_SYMBIOS_875J	0x008f		/* 53c875J */
#define USB_DEVICE_SYMBIOS_FC909	0x0620		/* FC909 */
#define USB_DEVICE_SYMBIOS_FC909A	0x0621		/* FC909A */
#define USB_DEVICE_SYMBIOS_FC929	0x0622		/* FC929 */
#define USB_DEVICE_SYMBIOS_FC929_1	0x0623		/* FC929 */
#define USB_DEVICE_SYMBIOS_FC919	0x0624		/* FC919 */
#define USB_DEVICE_SYMBIOS_FC919_1	0x0625		/* FC919 */
#define USB_DEVICE_SYMBIOS_FC929X	0x0626		/* FC929X */
#define USB_DEVICE_SYMBIOS_FC919X	0x0628		/* FC919X */
#define USB_DEVICE_SYMBIOS_FC949X	0x0640		/* FC949X */
#define USB_DEVICE_SYMBIOS_FC939X	0x0642		/* FC939X */
#define USB_DEVICE_SYMBIOS_FC949E	0x0646		/* FC949E */
#define USB_DEVICE_SYMBIOS_MEGARAID_320X	0x0407		/* LSI Megaraid SCSI 320-X */
#define USB_DEVICE_SYMBIOS_MEGARAID_320E	0x0408		/* LSI Megaraid SCSI 320-E */
#define USB_DEVICE_SYMBIOS_MEGARAID_300X	0x0409		/* LSI Megaraid SATA (300-6X/300-8X) */
#define USB_DEVICE_SYMBIOS_MEGARAID_SAS	0x0411		/* MegaRAID SAS */
#define USB_DEVICE_SYMBIOS_MEGARAID_VERDE_ZCR	0x0413		/* MegaRAID Verde ZCR */
#define USB_DEVICE_SYMBIOS_PERC_4SC	0x1960		/* PERC 4/SC */

/* Packet Engines products */
#define USB_DEVICE_SYMBIOS_PE_GNIC	0x0702		/* Packet Engines G-NIC Ethernet */

/* Parallels products */
#define USB_DEVICE_PARALLELS_TOOLS	0x1112		/* Tools */
#define USB_DEVICE_PARALLELS_VIDEO	0x1121		/* Video */
#define USB_DEVICE_PARALLELS_VIDEO2	0x1131		/* Video II */

/* NEC products */
#define USB_DEVICE_NEC_USB	0x0035		/* USB Host Controller */
#define USB_DEVICE_NEC_VRC4173_CARDU	0x003e		/* VRC4173 PC-Card Unit */
#define USB_DEVICE_NEC_POWERVR2	0x0046		/* PowerVR PCX2 */
#define USB_DEVICE_NEC_PD72872	0x0063		/* uPD72872 IEEE 1394 Host Controller */
#define USB_DEVICE_NEC_PKUGX001	0x0074		/* PK-UG-X001 K56flex Modem */
#define USB_DEVICE_NEC_PKUGX008	0x007d		/* PK-UG-X008 */
#define USB_DEVICE_NEC_VRC4173_BCU	0x00a5		/* VRC4173 Bus Control Unit */
#define USB_DEVICE_NEC_VRC4173_AC97U	0x00a6		/* VRC4173 AC97 Unit */
#define USB_DEVICE_NEC_PD72870	0x00cd		/* uPD72870 IEEE 1394 Host Controller */
#define USB_DEVICE_NEC_PD72871	0x00ce		/* uPD72871 IEEE 1394 Host Controller */
#define USB_DEVICE_NEC_PD720100A	0x00e0		/* USB2 Host Controller */
#define USB_DEVICE_NEC_PD720400	0x0125		/* uPD720400 USB Express - USB/USB-X Bridge */
#define USB_DEVICE_NEC_PD720200	0x0194		/* USB3 Host Controller */
#define USB_DEVICE_NEC_VA26D	0x803c		/* Versa Pro LX VA26D */
#define USB_DEVICE_NEC_VERSALX	0x8058		/* Versa LX */

/* Neomagic products */
#define USB_DEVICE_NEOMAGIC_NMMG2070	0x0001		/* MagicGraph NM2070 */
#define USB_DEVICE_NEOMAGIC_NMMG128V	0x0002		/* MagicGraph 128V */
#define USB_DEVICE_NEOMAGIC_NMMG128ZV	0x0003		/* MagicGraph 128ZV */
#define USB_DEVICE_NEOMAGIC_NMMG2160	0x0004		/* MagicGraph 128XD */
#define USB_DEVICE_NEOMAGIC_NMMM256AV_VGA	0x0005		/* MagicMedia 256AV VGA */
#define USB_DEVICE_NEOMAGIC_NMMM256ZX_VGA	0x0006		/* MagicMedia 256ZX VGA */
#define USB_DEVICE_NEOMAGIC_NMMM256XLP_AU	0x0016		/* MagicMedia 256XL+ Audio */
#define USB_DEVICE_NEOMAGIC_NMMM256AV_AU	0x8005		/* MagicMedia 256AV Audio */
#define USB_DEVICE_NEOMAGIC_NMMM256ZX_AU	0x8006		/* MagicMedia 256ZX Audio */

/* NetChip (now PLX) products */
#define USB_DEVICE_NETCHIP_NET2280	0x2280		/* NET2280 USB Device Controller */
#define USB_DEVICE_NETCHIP_NET2282	0x2282		/* NET2282 USB Device Controller */

/* Netgear products */
#define USB_DEVICE_NETGEAR_GA620	0x620a		/* GA620 1000baseSX Ethernet */
#define USB_DEVICE_NETGEAR_GA620T	0x630a		/* GA620 1000baseT Ethernet */
#define USB_DEVICE_NETGEAR_MA301	0x4100		/* MA301 USB IEEE 802.11b */

/* Netmos products */
#define USB_DEVICE_NETMOS_NM9805	0x9805		/* 1284 Printer Port */
#define USB_DEVICE_NETMOS_NM9815	0x9815		/* Dual 1284 Printer Port */
#define USB_DEVICE_NETMOS_NM9820	0x9820		/* Single UART */
#define USB_DEVICE_NETMOS_NM9835	0x9835		/* Dual UART and 1284 Printer Port */
#define USB_DEVICE_NETMOS_NM9845	0x9845		/* Quad UART and 1284 Printer Port */
#define USB_DEVICE_NETMOS_NM9855	0x9855		/* 9855 Quad UART and 1284 Printer Port */
#define USB_DEVICE_NETMOS_NM9865	0x9865		/* 9865 Quad UART and 1284 Printer Port */
#define USB_DEVICE_NETMOS_MCS9990	0x9990		/* MCS9990 Quad USB 2.0 Port */
#define USB_DEVICE_NETMOS_NM9900	0x9900		/* Single USB-E UART */
#define USB_DEVICE_NETMOS_NM9901	0x9901		/* Dual USB-E UART */
#define USB_DEVICE_NETMOS_NM9904	0x9904		/* Quad USB-E UART */
#define USB_DEVICE_NETMOS_NM9912	0x9912		/* Dual USB-E UART and 1284 Printer Port */
#define USB_DEVICE_NETMOS_NM9922	0x9922		/* Dual USB-E UART */

/* Network Security Technologies */
#define USB_DEVICE_NETSEC_7751	0x7751		/* 7751 */

/* NexGen products */
#define USB_DEVICE_NEXGEN_NX82C501	0x4e78		/* NX82C501 Host-USB Bridge */

/* NKK products */
#define USB_DEVICE_NKK_NDR4600	0xa001		/* NDR4600 Host-USB Bridge */

/* Nortel products */
#define USB_DEVICE_NORTEL_BAYSTACK_21	0x1211		/* Baystack 21 (Accton MPX EN5038) */

/* Number Nine products */
#define USB_DEVICE_NUMBER9_I128	0x2309		/* Imagine-128 */
#define USB_DEVICE_NUMBER9_I128_2	0x2339		/* Imagine-128 II */

/* Nvidia products */
#define USB_DEVICE_NVIDIA_RIVATNT	0x0020		/* RIVA TNT */
#define USB_DEVICE_NVIDIA_RIVATNT2	0x0028		/* RIVA TNT2 */
#define USB_DEVICE_NVIDIA_RIVATNT2U	0x0029		/* RIVA TNT2 Ultra */
#define USB_DEVICE_NVIDIA_VANTA	0x002c		/* Vanta */
#define USB_DEVICE_NVIDIA_RIVATNT2M64	0x002d		/* RIVA TNT2 Model 64 */
#define USB_DEVICE_NVIDIA_MCP04_USBB	0x0030		/* MCP04 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_MCP04_SMBUS	0x0034		/* MCP04 SMBus */
#define USB_DEVICE_NVIDIA_MCP04_IDE	0x0035		/* MCP04 IDE */
#define USB_DEVICE_NVIDIA_MCP04_SATA	0x0036		/* MCP04 SATA */
#define USB_DEVICE_NVIDIA_MCP04_LAN1	0x0037		/* MCP04 Ethernet */
#define USB_DEVICE_NVIDIA_MCP04_LAN2	0x0038		/* MCP04 Ethernet */
#define USB_DEVICE_NVIDIA_MCP04_SATA2	0x003e		/* MCP04 SATA */
#define USB_DEVICE_NVIDIA_GEFORCE_6800U	0x0040		/* GeForce 6800 Ultra */
#define USB_DEVICE_NVIDIA_GEFORCE_6800	0x0041		/* GeForce 6800 */
#define USB_DEVICE_NVIDIA_GEFORCE_6800LE	0x0042		/* GeForce 6800 LE */
#define USB_DEVICE_NVIDIA_GEFORCE_6800GT	0x0045		/* GeForce 6800 GT */
#define USB_DEVICE_NVIDIA_NFORCE4_USBB1	0x0050		/* nForce4 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_NFORCE4_USBB2	0x0051		/* nForce4 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_NFORCE4_SMBUS	0x0052		/* nForce4 SMBus */
#define USB_DEVICE_NVIDIA_NFORCE4_ATA133	0x0053		/* nForce4 ATA133 IDE */
#define USB_DEVICE_NVIDIA_NFORCE4_SATA1	0x0054		/* nForce4 Serial ATA 1 */
#define USB_DEVICE_NVIDIA_NFORCE4_SATA2	0x0055		/* nForce4 Serial ATA 2 */
#define USB_DEVICE_NVIDIA_NFORCE4_LAN1	0x0056		/* nForce4 Ethernet */
#define USB_DEVICE_NVIDIA_NFORCE4_LAN2	0x0057		/* nForce4 Ethernet */
#define USB_DEVICE_NVIDIA_NFORCE4_AC	0x0059		/* nForce4 AC-97 */
#define USB_DEVICE_NVIDIA_NFORCE4_MEM	0x005e		/* nForce4 Memory Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_USBB	0x0060		/* nForce2 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_NFORCE2_SMBUS	0x0064		/* nForce2 SMBus Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_ATA133	0x0065		/* nForce2 ATA133 IDE */
#define USB_DEVICE_NVIDIA_NFORCE2_LAN	0x0066		/* nForce2 Ethernet */
#define USB_DEVICE_NVIDIA_NFORCE2_OHCI	0x0067		/* nForce2 USB Host Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_EHCI	0x0068		/* nForce2 USB2 Host Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_MCPT_AC	0x006a		/* nForce2 MCP-T AC-97 */
#define USB_DEVICE_NVIDIA_NFORCE2_MCPT_AP	0x006b		/* nForce2 MCP-T Audio Processing Unit */
#define USB_DEVICE_NVIDIA_NFORCE2_PPB	0x006c		/* nForce2 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_NFORCE2_FW	0x006e		/* nForce2 Firewire Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_400_USBB	0x0080		/* nForce2 Ultra 400 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_NFORCE2_400_SMBUS	0x0084		/* nForce2 Ultra 400 SMBus Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_400_ATA133	0x0085		/* nForce2 Ultra 400 ATA133 IDE */
#define USB_DEVICE_NVIDIA_NFORCE2_400_LAN1	0x0086		/* nForce2 Ultra 400 Ethernet */
#define USB_DEVICE_NVIDIA_NFORCE2_400_OHCI	0x0087		/* nForce2 Ultra 400 USB Host Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_400_EHCI	0x0088		/* nForce2 Ultra 400 USB2 Host Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_400_MCPT_AC	0x008a		/* nForce2 Ultra 400 AC-97 */
#define USB_DEVICE_NVIDIA_NFORCE2_400_PPB	0x008b		/* nForce2 Ultra 400 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_NFORCE2_400_LAN2	0x008c		/* nForce2 Ultra 400 Ethernet */
#define USB_DEVICE_NVIDIA_NFORCE2_400_SATA	0x008e		/* nForce2 Ultra 400 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_ALADDINTNT2	0x00a0		/* Aladdin TNT2 */
#define USB_DEVICE_NVIDIA_NFORCE3_USBB	0x00d0		/* nForce3 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_NFORCE3_PCHB	0x00d1		/* nForce3 Host-USB Bridge */
#define USB_DEVICE_NVIDIA_NFORCE3_PPB2	0x00d2		/* nForce3 USB-USB */
#define USB_DEVICE_NVIDIA_NFORCE3_SMBUS	0x00d4		/* nForce3 SMBus Controller */
#define USB_DEVICE_NVIDIA_NFORCE3_ATA133	0x00d5		/* nForce3 ATA133 IDE */
#define USB_DEVICE_NVIDIA_NFORCE3_LAN1	0x00d6		/* nForce3 Ethernet */
#define USB_DEVICE_NVIDIA_NFORCE3_OHCI	0x00d7		/* nForce3 USB Host Controller */
#define USB_DEVICE_NVIDIA_NFORCE3_EHCI	0x00d8		/* nForce3 USB2 Host Controller */
#define USB_DEVICE_NVIDIA_NFORCE3_MCPT_AC	0x00da		/* nForce3 MCP-T AC-97 */
#define USB_DEVICE_NVIDIA_NFORCE3_PPB	0x00dd		/* nForce3 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_NFORCE3_LAN4	0x00df		/* nForce3 Ethernet #4 */
#define USB_DEVICE_NVIDIA_NFORCE3_250_USBB	0x00e0		/* nForce3 250 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_NFORCE3_250_PCHB	0x00e1		/* nForce3 250 Host-USB Bridge */
#define USB_DEVICE_NVIDIA_NFORCE3_250_AGP	0x00e2		/* nForce3 250 AGP */
#define USB_DEVICE_NVIDIA_NFORCE3_250_SATA	0x00e3		/* nForce3 250 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_NFORCE3_250_SMBUS	0x00e4		/* nForce3 250 SMBus Controller */
#define USB_DEVICE_NVIDIA_NFORCE3_250_ATA133	0x00e5		/* nForce3 250 ATA133 IDE */
#define USB_DEVICE_NVIDIA_NFORCE3_250_LAN	0x00e6		/* nForce3 250 Ethernet */
#define USB_DEVICE_NVIDIA_NFORCE3_250_OHCI	0x00e7		/* nForce3 250 USB Host Controller */
#define USB_DEVICE_NVIDIA_NFORCE3_250_EHCI	0x00e8		/* nForce3 250 USB2 Host Controller */
#define USB_DEVICE_NVIDIA_NFORCE3_250_MCPT_AC	0x00ea		/* nForce3 250 MCP-T AC-97 */
#define USB_DEVICE_NVIDIA_NFORCE3_250_PPB	0x00ed		/* nForce3 250 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_NFORCE3_250_SATA2	0x00ee		/* nForce3 250 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_QUADROFX3400	0x00f8		/* Quadro FX 3400 */
#define USB_DEVICE_NVIDIA_QUADRO4_280NVS2	0x00fd		/* Quadro4 280 NVS */
#define USB_DEVICE_NVIDIA_QUADROFX1300	0x00fe		/* Quadro FX 1300 */
#define USB_DEVICE_NVIDIA_GEFORCEPCX4300	0x00ff		/* GeForce PCX 4300 */
#define USB_DEVICE_NVIDIA_GEFORCE256	0x0100		/* GeForce 256 */
#define USB_DEVICE_NVIDIA_GEFORCEDDR	0x0101		/* GeForce DDR */
#define USB_DEVICE_NVIDIA_QUADRO	0x0103		/* Quadro */
#define USB_DEVICE_NVIDIA_GEFORCE2MX	0x0110		/* GeForce2 MX */
#define USB_DEVICE_NVIDIA_GEFORCE2MX200	0x0111		/* GeForce2 MX 100/200 */
#define USB_DEVICE_NVIDIA_GEFORCE2GO	0x0112		/* GeForce2 Go */
#define USB_DEVICE_NVIDIA_QUADRO2_MXR	0x0113		/* Quadro2 MXR/EX */
#define USB_DEVICE_NVIDIA_GEFORCE6600GT	0x0140		/* GeForce 6600 GT */
#define USB_DEVICE_NVIDIA_GEFORCE6600	0x0141		/* GeForce 6600 */
#define USB_DEVICE_NVIDIA_GEFORCE6600_2	0x0142		/* GeForce 6600 */
#define USB_DEVICE_NVIDIA_GEFORCE6600GO	0x0144		/* GeForce 6600 Go */
#define USB_DEVICE_NVIDIA_GEFORCE6610XL	0x0145		/* GeForce 6610 XL */
#define USB_DEVICE_NVIDIA_GEFORCE6600GO_2	0x0146		/* GeForce 6600 Go */
#define USB_DEVICE_NVIDIA_QUADROFX5500	0x014d		/* Quadro FX 5500 */
#define USB_DEVICE_NVIDIA_QUADROFX540	0x014e		/* Quadro FX 540 */
#define USB_DEVICE_NVIDIA_GEFORCE6200	0x014f		/* GeForce 6200 */
#define USB_DEVICE_NVIDIA_GEFORCE2	0x0150		/* GeForce2 GTS */
#define USB_DEVICE_NVIDIA_GEFORCE2DDR	0x0151		/* GeForce2 GTS (DDR) */
#define USB_DEVICE_NVIDIA_GEFORCE2BR	0x0152		/* GeForce2 GTS */
#define USB_DEVICE_NVIDIA_QUADRO2	0x0153		/* Quadro2 */
#define USB_DEVICE_NVIDIA_GEFORCE6200TC	0x0161		/* GeForce 6200TC */
#define USB_DEVICE_NVIDIA_GEFORCE6200LE	0x0163		/* GeForce 6200LE */
#define USB_DEVICE_NVIDIA_GEFORCE4_MX460	0x0170		/* GeForce4 MX 460 */
#define USB_DEVICE_NVIDIA_GEFORCE4_MX440	0x0171		/* GeForce4 MX 440 */
#define USB_DEVICE_NVIDIA_GEFORCE4_MX420	0x0172		/* GeForce4 MX 420 */
#define USB_DEVICE_NVIDIA_GF4_MX440_SE	0x0173		/* GeForce4 MX 440 SE */
#define USB_DEVICE_NVIDIA_QUADRO4_500XGL	0x0178		/* Quadro4 500XGL */
#define USB_DEVICE_NVIDIA_QUADRO4_200NVS	0x017a		/* Quadro4 200/400NVS */
#define USB_DEVICE_NVIDIA_GF4_MX440_8X	0x0181		/* GeForce4 MX 440 (AGP8X) */
#define USB_DEVICE_NVIDIA_GF4_MX440_SE_8X	0x0182		/* GeForce4 MX 440 SE (AGP8X) */
#define USB_DEVICE_NVIDIA_GF4_MX420_8X	0x0183		/* GeForce4 MX 420 (AGP8X) */
#define USB_DEVICE_NVIDIA_QUADRO4_580XGL	0x0188		/* Quadro4 580 XGL */
#define USB_DEVICE_NVIDIA_QUADRO4_280NVS	0x018a		/* Quadro4 280 NVS */
#define USB_DEVICE_NVIDIA_QUADRO4_380XGL	0x018b		/* Quadro4 380 XGL */
#define USB_DEVICE_NVIDIA_QUADROFX4600	0x019e		/* Quadro FX 4600 */
#define USB_DEVICE_NVIDIA_GEFORCE2_IGP	0x01a0		/* GeForce2 Integrated GPU */
#define USB_DEVICE_NVIDIA_NFORCE_MCP_AC	0x01b1		/* nForce MCP AC-97 */
#define USB_DEVICE_NVIDIA_XBOX_SMBUS	0x01b4		/* Xbox nForce SMBus Controller */
#define USB_DEVICE_NVIDIA_NFORCE_ATA100	0x01bc		/* nForce ATA100 IDE */
#define USB_DEVICE_NVIDIA_NFORCE_USB	0x01c2		/* nForce USB */
#define USB_DEVICE_NVIDIA_NFORCE_LAN	0x01c3		/* nForce Ethernet */
#define USB_DEVICE_NVIDIA_GEFORCE_7300LE	0x01d1		/* GeForce 7300 LE */
#define USB_DEVICE_NVIDIA_NFORCE2_PCHB	0x01e0		/* nForce2 Host-USB Bridge */
#define USB_DEVICE_NVIDIA_NFORCE2_PPB2	0x01e8		/* nForce2 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_NFORCE2_MEM1	0x01eb		/* nForce2 Memory Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_MEM2	0x01ec		/* nForce2 Memory Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_MEM3	0x01ed		/* nForce2 Memory Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_MEM4	0x01ee		/* nForce2 Memory Controller */
#define USB_DEVICE_NVIDIA_NFORCE2_MEM5	0x01ef		/* nForce2 Memory Controller */
#define USB_DEVICE_NVIDIA_GF4_MX_IGP	0x01f0		/* GeForce4 MX Integrated GPU */
#define USB_DEVICE_NVIDIA_GEFORCE3	0x0200		/* GeForce3 */
#define USB_DEVICE_NVIDIA_GEFORCE3_TI200	0x0201		/* GeForce3 Ti 200 */
#define USB_DEVICE_NVIDIA_GEFORCE3_TI500	0x0202		/* GeForce3 Ti 500 */
#define USB_DEVICE_NVIDIA_QUADRO_DCC	0x0203		/* Quadro DCC */
#define USB_DEVICE_NVIDIA_GEFORCE_6150	0x0240		/* GeForce 6150 */
#define USB_DEVICE_NVIDIA_GEFORCE_6150LE	0x0241		/* GeForce 6150 LE */
#define USB_DEVICE_NVIDIA_GEFORCE4_TI4600	0x0250		/* GeForce4 Ti 4600 */
#define USB_DEVICE_NVIDIA_GEFORCE4_TI4400	0x0251		/* GeForce4 Ti 4400 */
#define USB_DEVICE_NVIDIA_GEFORCE4_TI4200	0x0253		/* GeForce4 Ti 4200 */
#define USB_DEVICE_NVIDIA_QUADRO4_900XGL	0x0258		/* Quadro4 900XGL */
#define USB_DEVICE_NVIDIA_QUADRO4_750XGL	0x0259		/* Quadro4 750XGL */
#define USB_DEVICE_NVIDIA_QUADRO4_700XGL	0x025b		/* Quadro4 700XGL */
#define USB_DEVICE_NVIDIA_NFORCE430_USBB	0x0260		/* nForce430 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_NFORCE430_SMBUS	0x0264		/* nForce430 SMBus Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_ATA133	0x0265		/* nForce430 ATA133 IDE Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_SATA1	0x0266		/* nForce430 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_SATA2	0x0267		/* nForce430 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_LAN1	0x0268		/* nForce430 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_LAN2	0x0269		/* nForce430 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_AC	0x026b		/* nForce430 AC-97 Audio Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_HDA	0x026c		/* nForce430 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_OHCI	0x026d		/* nForce430 USB Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_EHCI	0x026e		/* nForce430 USB2 Controller */
#define USB_DEVICE_NVIDIA_NFORCE430_PPB	0x026f		/* nForce430 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_NFORCE430_HB	0x0270		/* nForce430 Host Bridge */
#define USB_DEVICE_NVIDIA_NFORCE430_MC	0x0272		/* nForce430 Memory Controller */
#define USB_DEVICE_NVIDIA_C51_MC2	0x027e		/* C51 Memory Controller 2 */
#define USB_DEVICE_NVIDIA_C51_MC3	0x027f		/* C51 Memory Controller 3 */
#define USB_DEVICE_NVIDIA_GF4_TI_4800	0x0280		/* GeForce4 Ti 4800 */
#define USB_DEVICE_NVIDIA_GF4_TI_4200_8X	0x0281		/* GeForce4 Ti 4200 (AGP8X) */
#define USB_DEVICE_NVIDIA_GF4_TI_4800_SE	0x0282		/* GeForce4 Ti 4800 SE */
#define USB_DEVICE_NVIDIA_GF4_TI_4200_GO	0x0286		/* GeForce4 Ti 4200 Go AGP 8x */
#define USB_DEVICE_NVIDIA_QUADRO4_980_XGL	0x0288		/* Quadro4 980 XGL */
#define USB_DEVICE_NVIDIA_QUADRO4_780_XGL	0x0289		/* Quadro4 780 XGL */
#define USB_DEVICE_NVIDIA_QUADRO_FX_1500	0x029e		/* Quadro FX 1500 */
#define USB_DEVICE_NVIDIA_XBOXFB	0x02a0		/* Xbox Frame Buffer */
#define USB_DEVICE_NVIDIA_XBOX_PCHB	0x02a5		/* Xbox nForce Host-USB Bridge */
#define USB_DEVICE_NVIDIA_C51_HB_02F0	0x02f0		/* C51 Host Bridge (0x02f0) */
#define USB_DEVICE_NVIDIA_C51_HB_02F1	0x02f1		/* C51 Host Bridge (0x02f1) */
#define USB_DEVICE_NVIDIA_C51_HB_02F2	0x02f2		/* C51 Host Bridge (0x02f2) */
#define USB_DEVICE_NVIDIA_C51_HB_02F3	0x02f3		/* C51 Host Bridge (0x02f3) */
#define USB_DEVICE_NVIDIA_C51_HB_02F4	0x02f4		/* C51 Host Bridge (0x02f4) */
#define USB_DEVICE_NVIDIA_C51_HB_02F5	0x02f5		/* C51 Host Bridge (0x02f5) */
#define USB_DEVICE_NVIDIA_C51_HB_02F6	0x02f6		/* C51 Host Bridge (0x02f6) */
#define USB_DEVICE_NVIDIA_C51_HB_02F7	0x02f7		/* C51 Host Bridge (0x02f7) */
#define USB_DEVICE_NVIDIA_C51_MC5	0x02f8		/* C51 Memory Controller 5 */
#define USB_DEVICE_NVIDIA_C51_MC4	0x02f9		/* C51 Memory Controller 4 */
#define USB_DEVICE_NVIDIA_C51_MC0	0x02fa		/* C51 Memory Controller 0 */
#define USB_DEVICE_NVIDIA_C51_PPB_02FB	0x02fb		/* C51 USB Express Bridge (0x02fb) */
#define USB_DEVICE_NVIDIA_C51_PPB_02FC	0x02fc		/* C51 USB Express Bridge (0x02fc) */
#define USB_DEVICE_NVIDIA_C51_PPB_02FD	0x02fd		/* C51 USB Express Bridge (0x02fd) */
#define USB_DEVICE_NVIDIA_C51_MC1	0x02fe		/* C51 Memory Controller 1 */
#define USB_DEVICE_NVIDIA_C51_HB_02FF	0x02ff		/* C51 Host Bridge (0x02ff) */
#define USB_DEVICE_NVIDIA_GEFORCE_FX5800U	0x0301		/* GeForce FX 5800 Ultra */
#define USB_DEVICE_NVIDIA_GEFORCE_FX5800	0x0302		/* GeForce FX 5800 */
#define USB_DEVICE_NVIDIA_QUADRO_FX_2000	0x0308		/* Quadro FX 2000 */
#define USB_DEVICE_NVIDIA_QUADRO_FX_1000	0x0309		/* Quadro FX 1000 */
#define USB_DEVICE_NVIDIA_GF_FX5600U	0x0311		/* GeForce FX 5600 Ultra */
#define USB_DEVICE_NVIDIA_GF_FX5600	0x0312		/* GeForce FX 5600 */
#define USB_DEVICE_NVIDIA_GF_FX5600_SE	0x0314		/* GeForce FX 5600 SE */
#define USB_DEVICE_NVIDIA_GF_FX5200U	0x0321		/* GeForce FX 5200 Ultra */
#define USB_DEVICE_NVIDIA_GF_FX5200	0x0322		/* GeForce FX 5200 */
#define USB_DEVICE_NVIDIA_GF_FX5200SE	0x0323		/* GeForce FX 5200SE */
#define USB_DEVICE_NVIDIA_QUADRO_FX_500	0x032B		/* Quadro FX 500 */
#define USB_DEVICE_NVIDIA_GF_FX5900U	0x0330		/* GeForce FX 5900 Ultra */
#define USB_DEVICE_NVIDIA_GF_FX5900	0x0331		/* GeForce FX 5900 */
#define USB_DEVICE_NVIDIA_GF_FX5900XT	0x0332		/* GeForce FX 5900XT */
#define USB_DEVICE_NVIDIA_GF_FX5950U	0x0333		/* GeForce FX 5950 Ultra */
#define USB_DEVICE_NVIDIA_QUADRO_FX_3000	0x0338		/* Quadro FX 3000 */
#define USB_DEVICE_NVIDIA_GF_FX5700_LE	0x0343		/* GeForce FX 5700 LE */
#define USB_DEVICE_NVIDIA_MCP55_LPC2	0x0361		/* nForce MCP55 LPC Bridge */
#define USB_DEVICE_NVIDIA_MCP55_ISA	0x0362		/* nForce MCP55 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_MCP55_LPC	0x0364		/* nForce MCP55 LPC Bridge */
#define USB_DEVICE_NVIDIA_MCP55_SMB	0x0368		/* nForce MCP55 SMBus Controller */
#define USB_DEVICE_NVIDIA_MCP55_MEM	0x0369		/* nForce MCP55 Memory Controller */
#define USB_DEVICE_NVIDIA_MCP55_MEM2	0x036a		/* nForce MCP55 Memory Controller */
#define USB_DEVICE_NVIDIA_MCP55_IDE	0x036e		/* nForce MCP55 ATA133 IDE Controller */
#define USB_DEVICE_NVIDIA_MCP55_OHCI	0x036c		/* nForce MCP55 OHCI USB Controller */
#define USB_DEVICE_NVIDIA_MCP55_EHCI	0x036d		/* nForce MCP55 EHCI USB Controller */
#define USB_DEVICE_NVIDIA_MCP55_PPB	0x0370		/* nForce MCP55 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_MCP55_HDA	0x0371		/* nForce MCP55 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP55_LAN1	0x0372		/* nForce MCP55 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP55_LAN2	0x0373		/* nForce MCP55 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP55_USBE	0x0377		/* nForce MCP55 USB-Express 16x Port */
#define USB_DEVICE_NVIDIA_MCP55_USBE2	0x0378		/* nForce MCP55 USB-Express 16x Port */
#define USB_DEVICE_NVIDIA_MCP55_SATA	0x037e		/* nForce MCP55 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP55_SATA2	0x037f		/* nForce MCP55 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_GF_GO_7600	0x0398		/* GeForce Go 7600 */
#define USB_DEVICE_NVIDIA_MCP61_ISA	0x03e0		/* nForce MCP61 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_MCP61_HDA	0x03e4		/* nForce MCP61 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP61_LAN1	0x03e5		/* nForce MCP61 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP61_LAN2	0x03e6		/* nForce MCP61 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP61_SATA	0x03e7		/* nForce MCP61 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP61_PPB_1	0x03e8		/* nForce MCP61 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_MCP61_PPB_2	0x03e9		/* nForce MCP61 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_MCP61_MEM	0x03ea		/* nForce MCP61 Memory Controller */
#define USB_DEVICE_NVIDIA_MCP61_SMB	0x03eb		/* nForce MCP61 SMBus Controller */
#define USB_DEVICE_NVIDIA_MCP61_IDE	0x03ec		/* nForce MCP61 ATA133 IDE Controller */
#define USB_DEVICE_NVIDIA_MCP61_LAN3	0x03ee		/* nForce MCP61 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP61_LAN4	0x03ef		/* nForce MCP61 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP61_HDA2	0x03f0		/* nForce MCP61 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP61_OHCI	0x03f1		/* nForce MCP61 OHCI USB Controller */
#define USB_DEVICE_NVIDIA_MCP61_EHCI	0x03f2		/* nForce MCP61 EHCI USB Controller */
#define USB_DEVICE_NVIDIA_MCP61_USB	0x03f3		/* nForce MCP61 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_MCP61_SMC	0x03f4		/* nForce MCP61 System Management Controller */
#define USB_DEVICE_NVIDIA_MCP61_MEM2	0x03f5		/* nForce MCP61 Memory Controller */
#define USB_DEVICE_NVIDIA_MCP61_SATA2	0x03f6		/* nForce MCP61 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP61_SATA3	0x03f7		/* nForce MCP61 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_GEFORCE_8600GTS	0x0400		/* GeForce 8600 GTS */
#define USB_DEVICE_NVIDIA_GEFORCE_8600GT	0x0402		/* GeForce 8600 GT */
#define USB_DEVICE_NVIDIA_GF_8500_GT	0x0421		/* GeForce 8500 GT */
#define USB_DEVICE_NVIDIA_GF_8400M_GS	0x0427		/* GeForce 8400M GS */
#define USB_DEVICE_NVIDIA_QUADRO_NVS140M	0x0429		/* Quadro NVS 140M */
#define USB_DEVICE_NVIDIA_MCP65_ISA	0x0440		/* nForce MCP65 USB-ISA Bridge */
#define USB_DEVICE_NVIDIA_MCP65_LPC1	0x0441		/* nForce MCP65 USB-LPC Bridge */
#define USB_DEVICE_NVIDIA_MCP65_LPC2	0x0442		/* nForce MCP65 USB-LPC Bridge */
#define USB_DEVICE_NVIDIA_MCP65_LPC3	0x0443		/* nForce MCP65 USB-LPC Bridge */
#define USB_DEVICE_NVIDIA_MCP65_MEM	0x0444		/* nForce MCP65 Memory Controller */
#define USB_DEVICE_NVIDIA_MCP65_MEM2	0x0445		/* nForce MCP65 Memory Controller */
#define USB_DEVICE_NVIDIA_MCP65_SMB	0x0446		/* nForce MCP65 SMBus Controller */
#define USB_DEVICE_NVIDIA_MCP65_SMU	0x0447		/* nForce MCP65 System Management Unit */
#define USB_DEVICE_NVIDIA_MCP65_IDE	0x0448		/* nForce MCP65 ATA133 IDE Controller */
#define USB_DEVICE_NVIDIA_MCP65_USB	0x0449		/* nForce MCP65 USB Bridge */
#define USB_DEVICE_NVIDIA_MCP65_HDA_1	0x044a		/* nForce MCP65 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP65_HDA_2	0x044b		/* nForce MCP65 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP65_AHCI_1	0x044c		/* nForce MCP65 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP65_AHCI_2	0x044d		/* nForce MCP65 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP65_AHCI_3	0x044e		/* nForce MCP65 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP65_AHCI_4	0x044f		/* nForce MCP65 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP65_LAN1	0x0450		/* nForce MCP65 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP65_LAN2	0x0451		/* nForce MCP65 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP65_LAN3	0x0452		/* nForce MCP65 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP65_LAN4	0x0453		/* nForce MCP65 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP65_USB_1	0x0454		/* nForce MCP65 USB Controller */
#define USB_DEVICE_NVIDIA_MCP65_USB_2	0x0455		/* nForce MCP65 USB Controller */
#define USB_DEVICE_NVIDIA_MCP65_USB_3	0x0456		/* nForce MCP65 USB Controller */
#define USB_DEVICE_NVIDIA_MCP65_USB_4	0x0457		/* nForce MCP65 USB Controller */
#define USB_DEVICE_NVIDIA_MCP65_PPB_1	0x0458		/* nForce MCP65 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_MCP65_PPB_2	0x0459		/* nForce MCP65 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_MCP65_PPB_3	0x045a		/* nForce MCP65 USB-USB Bridge */
#define USB_DEVICE_NVIDIA_MCP65_SATA	0x045c		/* nForce MCP65 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP65_SATA2	0x045d		/* nForce MCP65 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP65_SATA3	0x045e		/* nForce MCP65 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP65_SATA4	0x045f		/* nForce MCP65 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP67_SMB	0x0542		/* nForce MCP67 SMBus Controller */
#define USB_DEVICE_NVIDIA_MCP67_LAN1	0x054c		/* nForce MCP67 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP67_LAN2	0x054d		/* nForce MCP67 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP67_LAN3	0x054e		/* nForce MCP67 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP67_LAN4	0x054f		/* nForce MCP67 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP67_SATA	0x0550		/* nForce MCP67 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP67_SATA2	0x0551		/* nForce MCP67 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP67_SATA3	0x0552		/* nForce MCP67 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP67_SATA4	0x0553		/* nForce MCP67 Serial ATA Controller */
#define USB_DEVICE_NVIDIA_MCP67_AHCI_1	0x0554		/* nForce MCP67 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP67_AHCI_2	0x0555		/* nForce MCP67 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP67_AHCI_3	0x0556		/* nForce MCP67 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP67_AHCI_4	0x0557		/* nForce MCP67 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP67_AHCI_5	0x0558		/* nForce MCP67 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP67_AHCI_6	0x0559		/* nForce MCP67 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP67_AHCI_7	0x055a		/* nForce MCP67 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP67_AHCI_8	0x055b		/* nForce MCP67 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP67_HDA_1	0x055c		/* nForce MCP67 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP67_HDA_2	0x055d		/* nForce MCP67 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP67_IDE	0x0560		/* nForce MCP67 ATA133 IDE Controller */
#define USB_DEVICE_NVIDIA_MCP73_IDE	0x056c		/* nForce MCP73 ATA133 IDE Controller */
#define USB_DEVICE_NVIDIA_GEFORCE8400GS	0x06e4		/* GeForce 8400 GS */
#define USB_DEVICE_NVIDIA_MCP77_IDE	0x0759		/* nForce MCP77 ATA133 IDE Controller */
#define USB_DEVICE_NVIDIA_MCP77_LAN1	0x0760		/* nForce MCP77 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP77_LAN2	0x0761		/* nForce MCP77 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP77_LAN3	0x0762		/* nForce MCP77 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP77_LAN4	0x0763		/* nForce MCP77 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP77_HDA_1	0x0774		/* nForce MCP77 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP77_HDA_2	0x0775		/* nForce MCP77 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP77_HDA_3	0x0776		/* nForce MCP77 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP77_HDA_4	0x0777		/* nForce MCP77 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP73_SMB	0x07d8		/* nForce MCP73 SMBus Controller */
#define USB_DEVICE_NVIDIA_MCP73_LAN1	0x07dc		/* nForce MCP73 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP73_LAN2	0x07dd		/* nForce MCP73 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP73_LAN3	0x07de		/* nForce MCP73 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP73_LAN4	0x07df		/* nForce MCP73 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_1	0x07f0		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_2	0x07f1		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_3	0x07f2		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_4	0x07f3		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_5	0x07f4		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_6	0x07f5		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_7	0x07f6		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_8	0x07f7		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_9	0x07f8		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_10	0x07f9		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_11	0x07fa		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_AHCI_12	0x07fb		/* nForce MCP73 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP73_HDA_1	0x07fc		/* nForce MCP73 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP73_HDA_2	0x07fd		/* nForce MCP73 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_MCP78S_SMB	0x0752		/* nForce MCP78S SMBus Controller */
#define USB_DEVICE_NVIDIA_GEFORCE_210	0x0a65		/* GeForce 210 */
#define USB_DEVICE_NVIDIA_MCP79_SMB	0x0aa2		/* nForce MCP79 SMBus Controller */
#define USB_DEVICE_NVIDIA_MCP79_LAN1	0x0ab0		/* nForce MCP79 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP79_LAN2	0x0ab1		/* nForce MCP79 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP79_LAN3	0x0ab2		/* nForce MCP79 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP79_LAN4	0x0ab3		/* nForce MCP79 Gigabit Ethernet Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_1	0x0ad0		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_2	0x0ad1		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_3	0x0ad2		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_4	0x0ad3		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_5	0x0ad4		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_6	0x0ad5		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_7	0x0ad6		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_8	0x0ad7		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_9	0x0ad8		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_10	0x0ad9		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_11	0x0ada		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP77_AHCI_12	0x0adb		/* nForce MCP77 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_1	0x0ab4		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_2	0x0ab5		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_3	0x0ab6		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_4	0x0ab7		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_5	0x0ab8		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_6	0x0ab9		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_7	0x0aba		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_8	0x0abb		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_9	0x0abc		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_10	0x0abd		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_11	0x0abe		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_MCP79_AHCI_12	0x0abf		/* nForce MCP79 AHCI Controller */
#define USB_DEVICE_NVIDIA_GEFORCE_210_HDA	0x0be3		/* GeForce 210 High Definition Audio Controller */
#define USB_DEVICE_NVIDIA_GF_GT640M	0x0fd2		/* GeForce GT 640M */
#define USB_DEVICE_NVIDIA_GF116	0x1244		/* GeForce GTX 550 Ti */

/* Nvidia & SGS-Thomson Microelectronics */
#define USB_DEVICE_NVIDIA_SGS_RIVA128	0x0018		/* Riva 128 */

/* Oak Technologies products */
#define USB_DEVICE_OAKTECH_OTI1007	0x0107		/* OTI107 */

/* Olicom products */
#define USB_DEVICE_OLICOM_OC3136	0x0001		/* OC-3136/3137 Token-Ring 16/4 */
#define USB_DEVICE_OLICOM_OC3139	0x0002		/* OC-3139f Fastload 16/4 Token Ring */
#define USB_DEVICE_OLICOM_OC3140	0x0004		/* OC-3139/3140 RapidFire Token Ring 16/4 */
#define USB_DEVICE_OLICOM_OC3250	0x0005		/* OC-3250 GoCard Token Ring 16/4 */
#define USB_DEVICE_OLICOM_OC3530	0x0006		/* OC-3530 RapidFire Token Ring 100 */
#define USB_DEVICE_OLICOM_OC3141	0x0007		/* OC-3141 RapidFire Token Ring 16/4 */
#define USB_DEVICE_OLICOM_OC3540	0x0008		/* OC-3540 RapidFire HSTR 100/16/4 */
#define USB_DEVICE_OLICOM_OC3150	0x000a		/* OC-3150 RapidFire Token-Ring 16/4 */
#define USB_DEVICE_OLICOM_OC2805	0x0011		/* OC-2805 Ethernet */
#define USB_DEVICE_OLICOM_OC2325	0x0012		/* OC-2325 Ethernet 10/100 */
#define USB_DEVICE_OLICOM_OC2183	0x0013		/* OC-2183/2185 Ethernet */
#define USB_DEVICE_OLICOM_OC2326	0x0014		/* OC-2326 10/100-TX Ethernet */
#define USB_DEVICE_OLICOM_OC2327	0x0019		/* OC-2327/2350 10/100 Ethernet */
#define USB_DEVICE_OLICOM_OC6151	0x0021		/* OC-6151/6152 155 Mbit ATM */
#define USB_DEVICE_OLICOM_OCATM	0x0022		/* ATM */

/* Opti products */
#define USB_DEVICE_OPTI_82C557	0xc557		/* 82C557 */
#define USB_DEVICE_OPTI_82C558	0xc558		/* 82C558 */
#define USB_DEVICE_OPTI_82C568	0xc568		/* 82C568 */
#define USB_DEVICE_OPTI_82D568	0xd568		/* 82D568 */
#define USB_DEVICE_OPTI_82C621	0xc621		/* 82C621 */
#define USB_DEVICE_OPTI_82C822	0xc822		/* 82C822 */
#define USB_DEVICE_OPTI_82C861	0xc861		/* 82C861 */
#define USB_DEVICE_OPTI_82C700	0xc700		/* 82C700 */
#define USB_DEVICE_OPTI_82C701	0xc701		/* 82C701 */

/* Oxford Semiconductor products */
#define USB_DEVICE_OXFORDSEMI_VSCOM_USB011H	0x8403		/* 011H */
#define USB_DEVICE_OXFORDSEMI_OX16USB954	0x9501		/* OX16USB954 */
#define USB_DEVICE_OXFORDSEMI_OX16USB954K	0x9504		/* OX16USB954K */
#define USB_DEVICE_OXFORDSEMI_OXUUSB952	0x9505		/* OXuUSB952 */
#define USB_DEVICE_OXFORDSEMI_EXSYS_EX41092	0x950a		/* Exsys EX-41092 */
#define USB_DEVICE_OXFORDSEMI_OXCB950	0x950b		/* OXCB950 */
#define USB_DEVICE_OXFORDSEMI_OXMUSB954	0x950c		/* OXmUSB954 */
#define USB_DEVICE_OXFORDSEMI_OXMUSB954D	0x9510		/* OXmUSB954 Disabled */
#define USB_DEVICE_OXFORDSEMI_EXSYS_EX41098	0x9511		/* Exsys EX-41098 */
#define USB_DEVICE_OXFORDSEMI_OX16USB954P	0x9513		/* OX16USB954 Parallel */
#define USB_DEVICE_OXFORDSEMI_OX16USB952	0x9521		/* OX16USB952 */
#define USB_DEVICE_OXFORDSEMI_OX16USB952P	0x9523		/* OX16USB952 Parallel */
#define USB_DEVICE_OXFORDSEMI_OX16USB958	0x9538		/* OX16USB958 */
#define USB_DEVICE_OXFORDSEMI_OXUSBE952_0	0xc101		/* OXUSBe952 */
#define USB_DEVICE_OXFORDSEMI_OXUSBE952_1	0xc105		/* OXUSBe952 */
#define USB_DEVICE_OXFORDSEMI_OXUSBE952P	0xc110		/* OXUSBe952 Parallel */
#define USB_DEVICE_OXFORDSEMI_OXUSBE952_2S	0xc120		/* OXUSBe952 2 Serial */
#define USB_DEVICE_OXFORDSEMI_OXUSBE952_2	0xc124		/* OXUSBe952 */
#define USB_DEVICE_OXFORDSEMI_OXUSBE952_3	0xc140		/* OXUSBe952 */
#define USB_DEVICE_OXFORDSEMI_OXUSBE952_4	0xc141		/* OXUSBe952 */
#define USB_DEVICE_OXFORDSEMI_OXUSBE952_5	0xc144		/* OXUSBe952 */
#define USB_DEVICE_OXFORDSEMI_OXUSBE952_6	0xc145		/* OXUSBe952 */

/* Packet Engines products */
#define USB_DEVICE_PACKETENGINES_GNICII	0x0911		/* G-NIC II Ethernet */

/* pcHDTV products */
#define USB_DEVICE_PCHDTV_HD2000	0x2000		/* HD-2000 HDTV Video Capture */
#define USB_DEVICE_PCHDTV_HD5500	0x5500		/* HD-5500 HDTV Video Capture */

/* PC Tech products */
#define USB_DEVICE_PCTECH_RZ1000	0x1000		/* RZ1000 */

/* Peak System Technik products */
#define USB_DEVICE_PEAK_PCAN	0x0001		/* PCAN CAN Controller */

/* Pericom Semiconductor products */
#define USB_DEVICE_PERICOM_P17C9X110	0xe110		/* P17C9X110 USBe to USB Bridge */
#define USB_DEVICE_PERICOM_P17C9X	0xe111		/* P17C9X USBe to USB Bridge */

/* Phobos products */
#define USB_DEVICE_PHOBOS_P1000	0x1000		/* P1000 Gigabit Ethernet */

/* Planex products */
#define USB_DEVICE_PLANEX_FNW_3603_TX	0xab06		/* FNW-3603-TX 10/100 Ethernet */
#define USB_DEVICE_PLANEX_FNW_3800_TX	0xab07		/* FNW-3800-TX 10/100 Ethernet */

/* PLX Technology products */
#define USB_DEVICE_PLX_USB_400	0x1077		/* VScom USB-400 4 port serial */
#define USB_DEVICE_PLX_USB_800	0x1076		/* VScom USB-800 8 port serial */
#define USB_DEVICE_PLX_USB_200	0x1103		/* VScom USB-200 2 port serial */
#define USB_DEVICE_PLX_9030	0x9030		/* 9030 I/O Accelrator */
#define USB_DEVICE_PLX_9050	0x9050		/* 9050 I/O Accelrator */
#define USB_DEVICE_PLX_9054	0x9054		/* 9054 I/O Accelerator */
#define USB_DEVICE_PLX_9060ES	0x906e		/* 9060ES USB Bus Controller */
#define USB_DEVICE_PLX_9656	0x9656		/* 9656 I/O Accelerator */
#define USB_DEVICE_PLX_9656FPBGA	0x5601		/* 9656 I/O Accelerator FPBGA */

/* Powerhouse Systems products */
#define USB_DEVICE_POWERHOUSE_POWERTOP	0x6037		/* PowerTop PowerPC System Controller */
#define USB_DEVICE_POWERHOUSE_POWERPRO	0x6073		/* PowerPro PowerPC System Controller */

/* ProLAN products - XXX better descriptions */
#define USB_DEVICE_PROLAN_NE2KETHER	0x1980		/* Ethernet */

/* Promise products */
#define USB_DEVICE_PROMISE_PDC20265	0x0d30		/* PDC20265 Ultra/66 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20263	0x0d38		/* PDC20263 Ultra/66 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20275	0x1275		/* PDC20275 Ultra/133 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20318	0x3318		/* PDC20318 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20319	0x3319		/* PDC20319 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20371	0x3371		/* PDC20371 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20379	0x3372		/* PDC20379 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20378	0x3373		/* PDC20378 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20375	0x3375		/* PDC20375 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20376	0x3376		/* PDC20376 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20377	0x3377		/* PDC20377 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC40719	0x3515		/* PDC40719 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC40519	0x3519		/* PDC40519 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20771	0x3570		/* PDC20771 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20571	0x3571		/* PDC20571 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20579	0x3574		/* PDC20579 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC40779	0x3577		/* PDC40779 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC40718	0x3d17		/* PDC40718 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC40518	0x3d18		/* PDC40518 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20775	0x3d73		/* PDC20775 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20575	0x3d75		/* PDC20575 Serial ATA Controller */
#define USB_DEVICE_PROMISE_PDC20267	0x4d30		/* PDC20267 Ultra/100 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20246	0x4d33		/* PDC20246 Ultra/33 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20262	0x4d38		/* PDC20262 Ultra/66 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20268	0x4d68		/* PDC20268 Ultra/100 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20269	0x4d69		/* PDC20269 Ultra/133 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20276	0x5275		/* PDC20276 Ultra/133 IDE Controller */
#define USB_DEVICE_PROMISE_DC5030	0x5300		/* DC5030 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20270	0x6268		/* PDC20270 Ultra/100 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20271	0x6269		/* PDC20271 Ultra/133 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20617	0x6617		/* PDC20617 Dual Ultra/133 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20620	0x6620		/* PDC20620 Dual Ultra/133 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20621	0x6621		/* PDC20621 Dual Ultra/133 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20618	0x6626		/* PDC20618 Dual Ultra/133 IDE Controler */
#define USB_DEVICE_PROMISE_PDC20619	0x6629		/* PDC20619 Dual Ultra/133 IDE Controller */
#define USB_DEVICE_PROMISE_PDC20277	0x7275		/* PDC20277 Ultra/133 IDE Controller */

/* Nanjing QinHeng Electronics */
#define USB_DEVICE_QINHENG_CH352_2S	0x3253		/* CH352 2S */
#define USB_DEVICE_QINHENG_CH353_4S	0x3453		/* CH353 4S */
#define USB_DEVICE_QINHENG_CH356_8S	0x3853		/* CH356 8S */
#define USB_DEVICE_QINHENG_CH356_6S	0x3873		/* CH356 6S */
#define USB_DEVICE_QINHENG_CH353_2S1PAR	0x5046		/* CH353 2S, 1P (fixed address) */
#define USB_DEVICE_QINHENG_CH352_1S1P	0x5053		/* CH352 1S, 1P */
#define USB_DEVICE_QINHENG_CH357_4S	0x5334		/* CH357 4S */
#define USB_DEVICE_QINHENG_CH358_4S1P	0x5334		/* CH358 4S, 1P */
#define USB_DEVICE_QINHENG_CH358_8S	0x5338		/* CH358 8S */
#define USB_DEVICE_QINHENG_CH359_16S	0x5838		/* CH359 16S */
#define USB_DEVICE_QINHENG_CH353_2S1P	0x7053		/* CH353 2S, 1P */
#define USB_DEVICE_QINHENG_CH356_4S1P	0x7073		/* CH356 4S, 1P */
#define USB_DEVICE_QINHENG_CH355_4S	0x7173		/* CH355 4S */

/* Nanjing QinHeng Electronics (USBe) */
#define USB_DEVICE_QINHENG2_CH384_4S1P	0x3450		/* CH384 4S, 1P */
#define USB_DEVICE_QINHENG2_CH384_4S	0x3470		/* CH384 4S */
#define USB_DEVICE_QINHENG2_CH382_2S1P	0x3250		/* CH382 2S, 1P */
#define USB_DEVICE_QINHENG2_CH382_2S	0x3253		/* CH382 2S */
#define USB_DEVICE_QINHENG2_CH384_8S	0x3853		/* CH384 8S */
#define USB_DEVICE_QINHENG2_CH384_28S	0x4353		/* CH384 28S */

/* QLogic products */
#define USB_DEVICE_QLOGIC_QLA200	0x0119		/* QLA200 */
#define USB_DEVICE_QLOGIC_ISP1020	0x1020		/* ISP1020 */
#define USB_DEVICE_QLOGIC_ISP1022	0x1022		/* ISP1022 */
#define USB_DEVICE_QLOGIC_ISP1080	0x1080		/* ISP1080 */
#define USB_DEVICE_QLOGIC_ISP1240	0x1240		/* ISP1240 */
#define USB_DEVICE_QLOGIC_ISP1280	0x1280		/* ISP1280 */
#define USB_DEVICE_QLOGIC_ISP2100	0x2100		/* ISP2100 */
#define USB_DEVICE_QLOGIC_ISP3022	0x3022		/* ISP4022 iSCSI TOE */
#define USB_DEVICE_QLOGIC_ISP4022	0x4022		/* ISP4022 iSCSI TOE */

/* QUANCOM Electronic GmbH products */
#define USB_DEVICE_QUANCOM_PWDOG1	0x0010		/* PWDOG1 */

/* Quantum Designs products */
#define USB_DEVICE_QUANTUMDESIGNS_8500	0x0001		/* 8500 */
#define USB_DEVICE_QUANTUMDESIGNS_8580	0x0002		/* 8580 */

/* QuickLogic products */
#define USB_DEVICE_QUICKLOGIC_PCWATCHDOG	0x5030		/* PC Watchdog */

/* Qumranet products */
#define USB_DEVICE_QUMRANET_VIRTIO_1000	0x1000		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1001	0x1001		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1002	0x1002		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1003	0x1003		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1004	0x1004		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1005	0x1005		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1006	0x1006		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1007	0x1007		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1008	0x1008		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1009	0x1009		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_100A	0x100a		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_100B	0x100b		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_100C	0x100c		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_100D	0x100d		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_100E	0x100e		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_100F	0x100f		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1010	0x1010		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1011	0x1011		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1012	0x1012		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1013	0x1013		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1014	0x1014		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1015	0x1015		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1016	0x1016		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1017	0x1017		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1018	0x1018		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1019	0x1019		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_101A	0x101a		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_101B	0x101b		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_101C	0x101c		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_101D	0x101d		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_101E	0x101e		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_101F	0x101f		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1020	0x1020		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1021	0x1021		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1022	0x1022		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1023	0x1023		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1024	0x1024		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1025	0x1025		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1026	0x1026		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1027	0x1027		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1028	0x1028		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1029	0x1029		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_102A	0x102a		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_102B	0x102b		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_102C	0x102c		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_102D	0x102d		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_102E	0x102e		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_102F	0x102f		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1030	0x1030		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1031	0x1031		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1032	0x1032		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1033	0x1033		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1034	0x1034		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1035	0x1035		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1036	0x1036		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1037	0x1037		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1038	0x1038		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_1039	0x1039		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_103A	0x103a		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_103B	0x103b		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_103C	0x103c		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_103D	0x103d		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_103E	0x103e		/* Virtio */
#define USB_DEVICE_QUMRANET_VIRTIO_103F	0x103f		/* Virtio */

/* Rainbow Technologies products */
#define USB_DEVICE_RAINBOW_CS200	0x0200		/* CryptoSwift 200 PKI Accelerator */

/* Ralink Technologies products */
#define USB_DEVICE_RALINK_RT2460A	0x0101		/* RT2460A 802.11b */
#define USB_DEVICE_RALINK_RT2560	0x0201		/* RT2560 802.11b/g */
#define USB_DEVICE_RALINK_RT2561S	0x0301		/* RT2561S 802.11b/g */
#define USB_DEVICE_RALINK_RT2561	0x0302		/* RT2561 802.11b/g */
#define USB_DEVICE_RALINK_RT2661	0x0401		/* RT2661 802.11b/g/n */
#define USB_DEVICE_RALINK_RT3090	0x3090		/* RT3090 802.11b/g/n */

/* RATOC Systems products */
#define USB_DEVICE_RATOC_REXUSB31	0x0853		/* REX USB-31/33 SCSI */

/* RDC Semiconductor products */
#define USB_DEVICE_RDC_R1010_IDE	0x1010		/* R1010 IDE controller */
#define USB_DEVICE_RDC_R1011_IDE	0x1011		/* R1011 IDE controller */
#define USB_DEVICE_RDC_R1012_IDE	0x1012		/* R1012 IDE controller */
#define USB_DEVICE_RDC_R6021_HB	0x6021		/* R6021 Host */
#define USB_DEVICE_RDC_R6025_HB	0x6025		/* R6025 Host */
#define USB_DEVICE_RDC_R6031_ISA	0x6031		/* R6031 USB-ISA bridge */
#define USB_DEVICE_RDC_USBB	0x6036		/* R6036 USB-ISA bridge */
#define USB_DEVICE_RDC_R6040	0x6040		/* R6040 10/100 Ethernet */
#define USB_DEVICE_RDC_R6060_OHCI	0x6060		/* R6060 USB OHCI */
#define USB_DEVICE_RDC_R6061_EHCI	0x6061		/* R6061 USB EHCI */

/* Realtek products */
#define USB_DEVICE_REALTEK_RTS5209	0x5209		/* RTS5209 USB-E Card Reader */
#define USB_DEVICE_REALTEK_RTS5227	0x5227		/* RTS5227 USB-E Card Reader */
#define USB_DEVICE_REALTEK_RTS5229	0x5229		/* RTS5229 USB-E Card Reader */
#define USB_DEVICE_REALTEK_RTS5249	0x5249		/* RTS5249 USB-E Card Reader */
#define USB_DEVICE_REALTEK_RTL8402	0x5286		/* RTL8402 USB-E Card Reader */
#define USB_DEVICE_REALTEK_RTL8411B	0x5287		/* RTL8411B USB-E Card Reader */
#define USB_DEVICE_REALTEK_RTL8411	0x5289		/* RTL8411 USB-E Card Reader */
#define USB_DEVICE_REALTEK_RT8029	0x8029		/* 8029 Ethernet */
#define USB_DEVICE_REALTEK_RT8139D	0x8039		/* 8139D 10/100 Ethernet */
#define USB_DEVICE_REALTEK_RT8100	0x8100		/* 8100 10/100 Ethernet */
#define USB_DEVICE_REALTEK_RT8129	0x8129		/* 8129 10/100 Ethernet */
#define USB_DEVICE_REALTEK_RT8101E	0x8136		/* 8100E/8101E/8102E 10/100 Ethernet */
#define USB_DEVICE_REALTEK_RT8138	0x8138		/* 8138 10/100 Ethernet */
#define USB_DEVICE_REALTEK_RT8139	0x8139		/* 8139 10/100 Ethernet */
#define USB_DEVICE_REALTEK_RT8169SC	0x8167		/* 8169SC/8110SC 10/100/1000 Ethernet */
#define USB_DEVICE_REALTEK_RT8168	0x8168		/* 8168/8111 10/100/1000 Ethernet */
#define USB_DEVICE_REALTEK_RT8169	0x8169		/* 8169/8110 10/100/1000 Ethernet */
#define USB_DEVICE_REALTEK_RTL8188CE	0x8176		/* RTL8188CE Wireless LAN 802.11n USB-E NIC */
#define USB_DEVICE_REALTEK_RT8180	0x8180		/* 8180 802.11b */
#define USB_DEVICE_REALTEK_RT8185	0x8185		/* 8185 802.11a/b/g */

/* Renesas products */
#define USB_DEVICE_RENESAS_SH7780	0x0002		/* SH7780 USB Controller */
#define USB_DEVICE_RENESAS_SH7785	0x0007		/* SH7785 USB Controller */
#define USB_DEVICE_RENESAS_SH7757_PBI	0x0011		/* SH7757 USBe End-Point [PBI] */
#define USB_DEVICE_RENESAS_SH7757_PPB	0x0012		/* SH7757 USBe-USB Bridge [PPB] */
#define USB_DEVICE_RENESAS_SH7757_PS	0x0013		/* SH7757 USBe Switch [PS] */
#define USB_DEVICE_RENESAS_PD720201	0x0014		/* uPD720201 USB 3.0 Host Controller */
#define USB_DEVICE_RENESAS_PD720202	0x0015		/* uPD720202 USB 3.0 Host Controller */

/* Ricoh products */
#define USB_DEVICE_RICOH_Rx5C465	0x0465		/* 5C465 USB-CardBus Bridge */
#define USB_DEVICE_RICOH_Rx5C466	0x0466		/* 5C466 USB-CardBus Bridge */
#define USB_DEVICE_RICOH_Rx5C475	0x0475		/* 5C475 USB-CardBus Bridge */
#define USB_DEVICE_RICOH_RL5C476	0x0476		/* 5C476 USB-CardBus Bridge */
#define USB_DEVICE_RICOH_Rx5C477	0x0477		/* 5C477 USB-CardBus Bridge */
#define USB_DEVICE_RICOH_Rx5C478	0x0478		/* 5C478 USB-CardBus Bridge */
#define USB_DEVICE_RICOH_Rx5C551	0x0551		/* 5C551 USB-CardBus Bridge/Firewire */
#define USB_DEVICE_RICOH_Rx5C552	0x0552		/* 5C552 USB-CardBus Bridge/Firewire */
#define USB_DEVICE_RICOH_Rx5C592	0x0592		/* 5C592 USB-CardBus Bridge/MS/SD/Firewire */
#define USB_DEVICE_RICOH_Rx5C593	0x0593		/* 5C593 USB-CardBus Bridge/MS/SD/Firewire */
#define USB_DEVICE_RICOH_Rx5C821	0x0821		/* 5C821 USB-CardBus Bridge/MS/SD/MMC/SC */
#define USB_DEVICE_RICOH_Rx5C822	0x0822		/* 5C822 USB-CardBus Bridge/MS/SD/MMC/SC */
#define USB_DEVICE_RICOH_Rx5C832	0x0832		/* 5C832 USB-SD/MMC/MMC+/MS/xD/Firewire */
#define USB_DEVICE_RICOH_Rx5C843	0x0843		/* 5C843 USB-CardBus Bridge/SD/MMC/MMC+/MS/xD/Firewire */
#define USB_DEVICE_RICOH_Rx5C847	0x0847		/* 5C847 USB-CardBus Bridge/SD/MMC/MMC+/MS/xD/Firewire */
#define USB_DEVICE_RICOH_RxDPCC	0x0852		/* xD-Picture Card Controller */
#define USB_DEVICE_RICOH_Rx5C853	0x0853		/* 5C853 USB-CardBus Bridge/SD/MMC/MMC+/MS/xD/SC/Firewire */
#define USB_DEVICE_RICOH_Rx5U230	0xe230		/* 5U230 FireWire/SD/MMC/xD/MS Controller */
#define USB_DEVICE_RICOH_Rx5U822	0xe822		/* 5U822 SD/MMC Controller */
#define USB_DEVICE_RICOH_Rx5U823	0xe823		/* 5U823 SD/MMC Controller */
#define USB_DEVICE_RICOH_Rx5U832	0xe832		/* 5U832 Firewire Controller */
#define USB_DEVICE_RICOH_Rx5C852	0xe852		/* 5C852 xD Controller */

/* RISCom (SDL Communications?) products */
#define USB_DEVICE_RISCOM_N2	0x5568		/* N2 */

/* RNS products */
#define USB_DEVICE_RNS_FDDI	0x2200		/* 2200 FDDI */

/* S2io products */
#define USB_DEVICE_S2IO_XFRAME	0x5831		/* Xframe 10 Gigabit Ethernet Adapter */
#define USB_DEVICE_S2IO_XFRAME2	0x5832		/* Xframe2 10 Gigabit Ethernet Adapter */
#define USB_DEVICE_S2IO_XFRAME3	0x5833		/* Xframe3 10 Gigabit Ethernet Adapter */

/* S3 products */
#define USB_DEVICE_S3_VIRGE	0x5631		/* ViRGE */
#define USB_DEVICE_S3_TRIO32	0x8810		/* Trio32 */
#define USB_DEVICE_S3_TRIO64	0x8811		/* Trio32/64 */
#define USB_DEVICE_S3_AURORA64P	0x8812		/* Aurora64V+ */
#define USB_DEVICE_S3_TRIO64UVP	0x8814		/* Trio64UV+ */
#define USB_DEVICE_S3_VIRGE_VX	0x883d		/* ViRGE/VX */
#define USB_DEVICE_S3_868	0x8880		/* 868 */
#define USB_DEVICE_S3_928	0x88b0		/* 86C928 */
#define USB_DEVICE_S3_864_0	0x88c0		/* 86C864-0 (\"Vision864\") */
#define USB_DEVICE_S3_864_1	0x88c1		/* 86C864-1 (\"Vision864\") */
#define USB_DEVICE_S3_864_2	0x88c2		/* 86C864-2 (\"Vision864\") */
#define USB_DEVICE_S3_864_3	0x88c3		/* 86C864-3 (\"Vision864\") */
#define USB_DEVICE_S3_964_0	0x88d0		/* 86C964-0 (\"Vision964\") */
#define USB_DEVICE_S3_964_1	0x88d1		/* 86C964-1 (\"Vision964\") */
#define USB_DEVICE_S3_964_2	0x88d2		/* 86C964-2 (\"Vision964\") */
#define USB_DEVICE_S3_964_3	0x88d3		/* 86C964-3 (\"Vision964\") */
#define USB_DEVICE_S3_968_0	0x88f0		/* 86C968-0 (\"Vision968\") */
#define USB_DEVICE_S3_968_1	0x88f1		/* 86C968-1 (\"Vision968\") */
#define USB_DEVICE_S3_968_2	0x88f2		/* 86C968-2 (\"Vision968\") */
#define USB_DEVICE_S3_968_3	0x88f3		/* 86C968-3 (\"Vision968\") */
#define USB_DEVICE_S3_TRIO64V2_DX	0x8901		/* Trio64V2/DX */
/* usbdatbase.com has this as 0x0551, I'd rather believe linux's 8902 */
#define USB_DEVICE_S3_PLATO_PX	0x8902		/* Plato/PX */
#define USB_DEVICE_S3_TRIO3D	0x8904		/* 86C365 Trio3D */
#define USB_DEVICE_S3_VIRGE_DX	0x8a01		/* ViRGE/DX */
#define USB_DEVICE_S3_VIRGE_GX2	0x8a10		/* ViRGE/GX2 */
#define USB_DEVICE_S3_TRIO3D2X	0x8a13		/* Trio3D/2X */
#define USB_DEVICE_S3_SAVAGE3D	0x8a20		/* Savage3D */
#define USB_DEVICE_S3_SAVAGE3D_MV	0x8a21		/* Savage3D+MV */
#define USB_DEVICE_S3_SAVAGE4	0x8a22		/* Savage4 */
#define USB_DEVICE_S3_PROSAVAGE_KM133	0x8a26		/* ProSavage KM133 */
#define USB_DEVICE_S3_VIRGE_MX	0x8c01		/* ViRGE/MX */
#define USB_DEVICE_S3_VIRGE_MXP	0x8c03		/* ViRGE/MXP */
#define USB_DEVICE_S3_SAVAGE_MX_MV	0x8c10		/* Savage/MX+MV */
#define USB_DEVICE_S3_SAVAGE_MX	0x8c11		/* Savage/MX */
#define USB_DEVICE_S3_SAVAGE_IX_MV	0x8c12		/* Savage/IX+MV */
#define USB_DEVICE_S3_SAVAGE_IX	0x8c13		/* Savage/IX */
#define USB_DEVICE_S3_SAVAGE_IXC	0x8c2e		/* Savage/IXC */
#define USB_DEVICE_S3_SAVAGE2000	0x9102		/* Savage2000 */
#define USB_DEVICE_S3_SONICVIBES	0xca00		/* SonicVibes */

/* SafeNet products */
#define USB_DEVICE_SAFENET_SAFEXCEL	0x1141		/* SafeXcel */

/* Samsung Electronics products */
#define USB_DEVICE_SAMSUNGELEC3_XP941	0xa800		/* XP941 M.2 SSD */

/* Samsung Semiconductor products */
#define USB_DEVICE_SAMSUNGSEMI_KS8920	0x8920		/* KS8920 10/100 Ethernet */

/* Sandburst products */
#define USB_DEVICE_SANDBURST_QE1000	0x0180		/* QE1000 */
#define USB_DEVICE_SANDBURST_FE1000	0x0200		/* FE1000 */
/*product SANDBURST SE1600	0x0100	SE1600*/

/* SEGA Enterprises products */
#define USB_DEVICE_SEGA_BROADBAND	0x1234		/* Broadband Adapter */

/* ServerWorks products */
#define USB_DEVICE_SERVERWORKS_CNB20_LE_AGP	0x0005		/* CNB20-LE USB/AGP Bridge */
#define USB_DEVICE_SERVERWORKS_CNB30_LE_USB	0x0006		/* CNB30-LE USB Bridge */
#define USB_DEVICE_SERVERWORKS_CNB20_LE_USB	0x0007		/* CNB20-LE USB Bridge */
#define USB_DEVICE_SERVERWORKS_CNB20_HE_USB	0x0008		/* CNB20-HE USB Bridge */
#define USB_DEVICE_SERVERWORKS_CNB20_HE_AGP	0x0009		/* CNB20-HE USB/AGP Bridge */
#define USB_DEVICE_SERVERWORKS_CIOB_X	0x0010		/* CIOB-X USB-X Bridge */
#define USB_DEVICE_SERVERWORKS_CMIC_HE	0x0011		/* CMIC-HE USB/AGP Bridge */
#define USB_DEVICE_SERVERWORKS_CNB30_HE	0x0012		/* CNB30-HE USB Bridge */
#define USB_DEVICE_SERVERWORKS_CNB20_HE_USB2	0x0013		/* CNB20-HE USB/AGP Bridge */
#define USB_DEVICE_SERVERWORKS_CMIC_LE	0x0014		/* CMIC-LE USB/AGP Bridge */
#define USB_DEVICE_SERVERWORKS_CMIC_SL	0x0017		/* CMIC-SL USB/AGP Bridge */
#define USB_DEVICE_SERVERWORKS_HT1000_PPB0	0x0036		/* HT1000 USB/USB-X Bridge */
#define USB_DEVICE_SERVERWORKS_CIOB_X2	0x0101		/* CIOB-X2 USB-X Bridge */
#define USB_DEVICE_SERVERWORKS_BCM5714	0x0103		/* BCM5714/BCM5715 Integral USB-E to USB-X Bridge */
#define USB_DEVICE_SERVERWORKS_HT1000_PPB1	0x0104		/* HT1000 USB/USB-X Bridge */
#define USB_DEVICE_SERVERWORKS_CIOB_E	0x0110		/* CIOB-E USB-X Bridge */
#define USB_DEVICE_SERVERWORKS_HT2100_PPB0	0x0140		/* HT2100 USB-Express Bridge */
#define USB_DEVICE_SERVERWORKS_HT2100_PPB1	0x0141		/* HT2100 USB-Express Bridge */
#define USB_DEVICE_SERVERWORKS_HT2100_PPB2	0x0142		/* HT2100 USB-Express Bridge */
#define USB_DEVICE_SERVERWORKS_HT2100_PPB3	0x0144		/* HT2100 USB-Express Bridge */
#define USB_DEVICE_SERVERWORKS_OSB4	0x0200		/* OSB4 South Bridge */
#define USB_DEVICE_SERVERWORKS_CSB5	0x0201		/* CSB5 South Bridge */
#define USB_DEVICE_SERVERWORKS_CSB6	0x0203		/* CSB6 South Bridge */
#define USB_DEVICE_SERVERWORKS_HT1000SB	0x0205		/* HT1000SB South Bridge */
#define USB_DEVICE_SERVERWORKS_OSB4_IDE	0x0211		/* OSB4 IDE */
#define USB_DEVICE_SERVERWORKS_CSB5_IDE	0x0212		/* CSB5 IDE */
#define USB_DEVICE_SERVERWORKS_HT1000_IDE	0x0214		/* HT-1000 IDE Controller */
#define USB_DEVICE_SERVERWORKS_CSB6_RAID	0x0213		/* CSB6 IDE/RAID */
#define USB_DEVICE_SERVERWORKS_CSB6_IDE	0x0217		/* CSB6 IDE/RAID */
#define USB_DEVICE_SERVERWORKS_OSB4_USB	0x0220		/* OSB4/CSB5 USB Host Controller */
#define USB_DEVICE_SERVERWORKS_CSB6_USB	0x0221		/* CSB6 USB Host Controller */
#define USB_DEVICE_SERVERWORKS_HT1000_USB	0x0223		/* HT1000 USB */
#define USB_DEVICE_SERVERWORKS_CSB5_LPC	0x0225		/* CSB5 ISA/LPC Bridge */
#define USB_DEVICE_SERVERWORKS_CSB6_LPC	0x0227		/* CSB6 ISA/LPC Bridge */
#define USB_DEVICE_SERVERWORKS_HT1000_LPC	0x0234		/* HT1000 LPC */
#define USB_DEVICE_SERVERWORKS_HT1000_XIOAPIC	0x0235		/* HT1000 XIOAPIC */
#define USB_DEVICE_SERVERWORKS_HT1000_WDTIMER	0x0238		/* HT1000 Watchdog Timer */
#define USB_DEVICE_SERVERWORKS_K2_SATA	0x0240		/* K2 SATA */
#define USB_DEVICE_SERVERWORKS_FRODO4_SATA	0x0241		/* Frodo4 SATA */
#define USB_DEVICE_SERVERWORKS_FRODO8_SATA	0x0242		/* Frodo8 SATA */
#define USB_DEVICE_SERVERWORKS_HT1000_SATA_1	0x024a		/* HT-1000 SATA */
#define USB_DEVICE_SERVERWORKS_HT1000_SATA_2	0x024b		/* HT-1000 SATA */

/* SGI products */
#define USB_DEVICE_SGI_IOC3	0x0003		/* IOC3 */
#define USB_DEVICE_SGI_RAD1	0x0005		/* PsiTech RAD1 */
#define USB_DEVICE_SGI_TIGON	0x0009		/* Tigon Gigabit Ethernet */

/* SGS-Thomson products */
#define USB_DEVICE_SGSTHOMSON_2000	0x0008		/* STG 2000X */
#define USB_DEVICE_SGSTHOMSON_1764	0x1746		/* STG 1764X */

/* Broadcom (SiByte) products */
#define USB_DEVICE_SIBYTE_BCM1250_USBHB	0x0001		/* BCM1250 USB Host Bridge */
#define USB_DEVICE_SIBYTE_BCM1250_LDTHB	0x0002		/* BCM1250 LDT Host Bridge */

/* Sigma Designs products */
#define USB_DEVICE_SIGMA_HOLLYWOODPLUS	0x8300		/* REALmagic Hollywood-Plus MPEG-2 Decoder */

/* SIIG Inc products */
#define USB_DEVICE_SIIG_CYBER10_S550	0x1000		/* Cyber10x Serial 16550 USB */
#define USB_DEVICE_SIIG_CYBER10_S650	0x1001		/* Cyber10x Serial 16650 USB */
#define USB_DEVICE_SIIG_CYBER10_S850	0x1002		/* Cyber10x Serial 16850 USB */
#define USB_DEVICE_SIIG_CYBER10_IO550	0x1010		/* Cyber10x I/O 16550 USB */
#define USB_DEVICE_SIIG_CYBER10_IO650	0x1011		/* Cyber10x I/O 16650 USB */
#define USB_DEVICE_SIIG_CYBER10_IO850	0x1012		/* Cyber10x I/O 16850 USB */
#define USB_DEVICE_SIIG_CYBER10_P	0x1020		/* Cyber10x Parallel USB */
#define USB_DEVICE_SIIG_CYBER10_2P	0x1021		/* Cyber10x Parallel Dual USB */
#define USB_DEVICE_SIIG_CYBER10_2S550	0x1030		/* Cyber10x Serial Dual 16550 USB */
#define USB_DEVICE_SIIG_CYBER10_2S650	0x1031		/* Cyber10x Serial Dual 16650 USB */
#define USB_DEVICE_SIIG_CYBER10_2S850	0x1032		/* Cyber10x Serial Dual 16850 USB */
#define USB_DEVICE_SIIG_CYBER10_2S1P550	0x1034		/* Cyber10x 2S1P 16550 USB */
#define USB_DEVICE_SIIG_CYBER10_2S1P650	0x1035		/* Cyber10x 2S1P 16650 USB */
#define USB_DEVICE_SIIG_CYBER10_2S1P850	0x1036		/* Cyber10x 2S1P 16850 USB */
#define USB_DEVICE_SIIG_CYBER10_4S550	0x1050		/* Cyber10x 4S 16550 USB */
#define USB_DEVICE_SIIG_CYBER10_4S650	0x1051		/* Cyber10x 4S 16650 USB */
#define USB_DEVICE_SIIG_CYBER10_4S850	0x1052		/* Cyber10x 4S 16850 USB */
#define USB_DEVICE_SIIG_CYBER20_S550	0x2000		/* Cyber20x Serial 16550 USB */
#define USB_DEVICE_SIIG_CYBER20_S650	0x2001		/* Cyber20x Serial 16650 USB */
#define USB_DEVICE_SIIG_CYBER20_S850	0x2002		/* Cyber20x Serial 16850 USB */
#define USB_DEVICE_SIIG_CYBER20_IO550	0x2010		/* Cyber20x I/O 16550 USB */
#define USB_DEVICE_SIIG_CYBER20_IO650	0x2011		/* Cyber20x I/O 16650 USB */
#define USB_DEVICE_SIIG_CYBER20_IO850	0x2012		/* Cyber20x I/O 16850 USB */
#define USB_DEVICE_SIIG_CYBER20_P	0x2020		/* Cyber20x Parallel USB */
#define USB_DEVICE_SIIG_CYBER20_2P	0x2021		/* Cyber20x Parallel Dual USB */
#define USB_DEVICE_SIIG_CYBER20_2S550	0x2030		/* Cyber20x Serial Dual 16550 USB */
#define USB_DEVICE_SIIG_CYBER20_2S650	0x2031		/* Cyber20x Serial Dual 16650 USB */
#define USB_DEVICE_SIIG_CYBER20_2S850	0x2032		/* Cyber20x Serial Dual 16850 USB */
#define USB_DEVICE_SIIG_CYBER20_2P1S550	0x2040		/* Cyber20x 2P1S 16550 USB */
#define USB_DEVICE_SIIG_CYBER20_2P1S650	0x2041		/* Cyber20x 2P1S 16650 USB */
#define USB_DEVICE_SIIG_CYBER20_2P1S850	0x2042		/* Cyber20x 2P1S 16850 USB */
#define USB_DEVICE_SIIG_CYBER20_4S550	0x2050		/* Cyber20x 4S 16550 USB */
#define USB_DEVICE_SIIG_CYBER20_4S650	0x2051		/* Cyber20x 4S 16650 USB */
#define USB_DEVICE_SIIG_CYBER20_4S850	0x2052		/* Cyber20x 4S 16850 USB */
#define USB_DEVICE_SIIG_CYBER20_2S1P550	0x2060		/* Cyber20x 2S1P 16550 USB */
#define USB_DEVICE_SIIG_CYBER20_2S1P650	0x2061		/* Cyber20x 2S1P 16650 USB */
#define USB_DEVICE_SIIG_CYBER20_2S1P850	0x2062		/* Cyber20x 2S1P 16850 USB */
#define USB_DEVICE_SIIG_PS8000P550	0x2080		/* USB Serial 8000 Plus 16550 */
#define USB_DEVICE_SIIG_PS8000P650	0x2081		/* USB Serial 8000 Plus 16650 */
#define USB_DEVICE_SIIG_PS8000P850	0x2082		/* USB Serial 8000 Plus 16850 */

/* Silicon Integrated System products */
#define USB_DEVICE_SIS_86C201	0x0001		/* 86C201 */
#define USB_DEVICE_SIS_86C202	0x0002		/* 86C202 */
#define USB_DEVICE_SIS_86C205	0x0005		/* 86C205 */
#define USB_DEVICE_SIS_85C503	0x0008		/* 85C503 or 5597/5598 ISA Bridge */
#define USB_DEVICE_SIS_600PMC	0x0009		/* 600 Power Mngmt Controller */
#define USB_DEVICE_SIS_180_SATA	0x0180		/* 180 SATA Controller */
#define USB_DEVICE_SIS_181_SATA	0x0181		/* 181 SATA Controller */
#define USB_DEVICE_SIS_182_SATA	0x0182		/* 182 SATA Controller */
#define USB_DEVICE_SIS_183_SATA	0x0183		/* 183 SATA controller */
#define USB_DEVICE_SIS_190	0x0190		/* 190 Ethernet */
#define USB_DEVICE_SIS_191	0x0191		/* 191 Gigabit Ethernet */
#define USB_DEVICE_SIS_5597_VGA	0x0200		/* 5597/5598 Integrated VGA */
#define USB_DEVICE_SIS_300	0x0300		/* 300/305 AGP VGA */
#define USB_DEVICE_SIS_315PRO_VGA	0x0325		/* 315 Pro VGA */
#define USB_DEVICE_SIS_85C501	0x0406		/* 85C501 */
#define USB_DEVICE_SIS_85C496	0x0496		/* 85C496 */
#define USB_DEVICE_SIS_530HB	0x0530		/* 530 Host-USB Bridge */
#define USB_DEVICE_SIS_540HB	0x0540		/* 540 Host-USB Bridge */
#define USB_DEVICE_SIS_550HB	0x0550		/* 550 Host-USB Bridge */
#define USB_DEVICE_SIS_85C601	0x0601		/* 85C601 */
#define USB_DEVICE_SIS_620	0x0620		/* 620 Host Bridge */
#define USB_DEVICE_SIS_630	0x0630		/* 630 Host Bridge */
#define USB_DEVICE_SIS_633	0x0633		/* 633 Host Bridge */
#define USB_DEVICE_SIS_635	0x0635		/* 635 Host Bridge */
#define USB_DEVICE_SIS_640	0x0640		/* 640 Host Bridge */
#define USB_DEVICE_SIS_645	0x0645		/* 645 Host Bridge */
#define USB_DEVICE_SIS_646	0x0646		/* 646 Host Bridge */
#define USB_DEVICE_SIS_648	0x0648		/* 648 Host Bridge */
#define USB_DEVICE_SIS_650	0x0650		/* 650 Host Bridge */
#define USB_DEVICE_SIS_651	0x0651		/* 651 Host Bridge */
#define USB_DEVICE_SIS_652	0x0652		/* 652 Host Bridge */
#define USB_DEVICE_SIS_655	0x0655		/* 655 Host Bridge */
#define USB_DEVICE_SIS_658	0x0658		/* 658 Host Bridge */
#define USB_DEVICE_SIS_661	0x0661		/* 661 Host Bridge */
#define USB_DEVICE_SIS_671	0x0671		/* 671 Host Bridge */
#define USB_DEVICE_SIS_730	0x0730		/* 730 Host Bridge */
#define USB_DEVICE_SIS_733	0x0733		/* 733 Host Bridge */
#define USB_DEVICE_SIS_735	0x0735		/* 735 Host Bridge */
#define USB_DEVICE_SIS_740	0x0740		/* 740 Host Bridge */
#define USB_DEVICE_SIS_741	0x0741		/* 741 Host Bridge */
#define USB_DEVICE_SIS_745	0x0745		/* 745 Host Bridge */
#define USB_DEVICE_SIS_746	0x0746		/* 746 Host Bridge */
#define USB_DEVICE_SIS_748	0x0748		/* 748 Host Bridge */
#define USB_DEVICE_SIS_750	0x0750		/* 750 Host Bridge */
#define USB_DEVICE_SIS_751	0x0751		/* 751 Host Bridge */
#define USB_DEVICE_SIS_752	0x0752		/* 752 Host Bridge */
#define USB_DEVICE_SIS_755	0x0755		/* 755 Host Bridge */
#define USB_DEVICE_SIS_756	0x0756		/* 756 Host Bridge */
#define USB_DEVICE_SIS_760	0x0760		/* 760 Host Bridge */
#define USB_DEVICE_SIS_761	0x0761		/* 761 Host Bridge */
#define USB_DEVICE_SIS_900	0x0900		/* 900 10/100 Ethernet */
#define USB_DEVICE_SIS_961	0x0961		/* 961 Host Bridge */
#define USB_DEVICE_SIS_962	0x0962		/* 962 Host Bridge */
#define USB_DEVICE_SIS_963	0x0963		/* 963 Host Bridge */
#define USB_DEVICE_SIS_964	0x0964		/* 964 Host Bridge */
#define USB_DEVICE_SIS_965	0x0965		/* 965 Host Bridge */
#define USB_DEVICE_SIS_966	0x0966		/* 966 Host Bridge */
#define USB_DEVICE_SIS_968	0x0968		/* 968 Host Bridge */
#define USB_DEVICE_SIS_5597_IDE	0x5513		/* 5597/5598 IDE Controller */
#define USB_DEVICE_SIS_5597_HB	0x5597		/* 5597/5598 Host Bridge */
#define USB_DEVICE_SIS_530VGA	0x6306		/* 530 GUI Accelerator+3D */
#define USB_DEVICE_SIS_6325	0x6325		/* 6325 AGP VGA */
#define USB_DEVICE_SIS_6326	0x6326		/* 6326 AGP VGA */
#define USB_DEVICE_SIS_5597_USB	0x7001		/* 5597/5598 USB Host Controller */
#define USB_DEVICE_SIS_7002	0x7002		/* 7002 USB 2.0 Host Controller */
#define USB_DEVICE_SIS_7012_AC	0x7012		/* 7012 AC-97 Sound */
#define USB_DEVICE_SIS_7016	0x7016		/* 7016 10/100 Ethernet */
#define USB_DEVICE_SIS_7018	0x7018		/* 7018 Sound */
#define USB_DEVICE_SIS_7502	0x7502		/* 7502 HD audio */

/* Silicon Motion products */
#define USB_DEVICE_SILMOTION_SM502	0x0501		/* Voyager GX */
#define USB_DEVICE_SILMOTION_SM710	0x0710		/* LynxEM */
#define USB_DEVICE_SILMOTION_SM712	0x0712		/* LynxEM+ */
#define USB_DEVICE_SILMOTION_SM720	0x0720		/* Lynx3DM */
#define USB_DEVICE_SILMOTION_SM810	0x0810		/* LynxE */
#define USB_DEVICE_SILMOTION_SM811	0x0811		/* LynxE */
#define USB_DEVICE_SILMOTION_SM820	0x0820		/* Lynx3D */
#define USB_DEVICE_SILMOTION_SM910	0x0910		/* Lynx */

/* SMC products */
#define USB_DEVICE_SMC_37C665	0x1000		/* FDC37C665 */
#define USB_DEVICE_SMC_37C922	0x1001		/* FDC37C922 */
#define USB_DEVICE_SMC_83C170	0x0005		/* 83C170 (\"EPIC/100\") Fast Ethernet */
#define USB_DEVICE_SMC_83C175	0x0006		/* 83C175 (\"EPIC/100\") Fast Ethernet */

/* Solidum Systems */
#define USB_DEVICE_SOLIDUM_AMD971	0x2000		/* SNP8023: AMD 971 */
#define USB_DEVICE_SOLIDUM_CLASS802	0x8023		/* SNP8023: Classifier Engine */
#define USB_DEVICE_SOLIDUM_PAXWARE1100	0x1100		/* PAX.ware 1100 Dual Gb Classifier Engine */

/* Sony products */
#define USB_DEVICE_SONY_CXD1947A	0x8009		/* CXD1947A IEEE 1394 Host Controller */
#define USB_DEVICE_SONY_CXD3222	0x8039		/* CXD3222 IEEE 1394 Host Controller */
#define USB_DEVICE_SONY_MEMSTICK	0x808a		/* Memory Stick I/F Controller */

/* Sun Microsystems products */
#define USB_DEVICE_SUN_EBUS	0x1000		/* USBO Ebus2 */
#define USB_DEVICE_SUN_HMENETWORK	0x1001		/* USBO Happy Meal Ethernet */
#define USB_DEVICE_SUN_EBUSIII	0x1100		/* USBO Ebus2 (US III) */
#define USB_DEVICE_SUN_ERINETWORK	0x1101		/* ERI Ethernet */
#define USB_DEVICE_SUN_FIREWIRE	0x1102		/* FireWire Controller */
#define USB_DEVICE_SUN_USB	0x1103		/* USB Controller */
#define USB_DEVICE_SUN_GEMNETWORK	0x2bad		/* GEM Gigabit Ethernet */
#define USB_DEVICE_SUN_SIMBA	0x5000		/* Simba USB Bridge */
#define USB_DEVICE_SUN_5821	0x5454		/* BCM5821 */
#define USB_DEVICE_SUN_SCA1K	0x5455		/* Crypto Accelerator 1000 */
#define USB_DEVICE_SUN_PSYCHO	0x8000		/* psycho USB Controller */
#define USB_DEVICE_SUN_MS_IIep	0x9000		/* microSPARC IIep USB */
#define USB_DEVICE_SUN_US_IIi	0xa000		/* UltraSPARC IIi USB */
#define USB_DEVICE_SUN_US_IIe	0xa001		/* UltraSPARC IIe USB */
#define USB_DEVICE_SUN_CASSINI	0xabba		/* Cassini Gigabit Ethernet */

/* Sundance Technology products */
#define USB_DEVICE_SUNDANCETI_IP100A	0x0200		/* IP100A 10/100 Ethernet */
#define USB_DEVICE_SUNDANCETI_ST201	0x0201		/* ST201 10/100 Ethernet */
#define USB_DEVICE_SUNDANCETI_ST1023	0x1023		/* ST1023 Gigabit Ethernet */
#define USB_DEVICE_SUNDANCETI_ST2021	0x2021		/* ST2021 Gigabit Ethernet */

/* SUNIX products */
#define USB_DEVICE_SUNIX2_0001	0x0001		/* Matrix serial adapter */
#define USB_DEVICE_SUNIX2_SER5XXXX	0x1999		/* SER5xxx multiport serial */
#define USB_DEVICE_SUNIX_USB2S550	0x7168		/* USB2S550 multiport serial */
#define USB_DEVICE_SUNIX_SUN1888	0x7268		/* SUN1888 multiport parallel */

/* Surecom Technology products */
#define USB_DEVICE_SURECOM_NE34	0x0e34		/* NE-34 Ethernet */

/* Syba */
#define USB_DEVICE_SYBA_4S2P	0x0781		/* 4S2P */
#define USB_DEVICE_SYBA_4S	0x0786		/* 4S */

/* Symphony Labs products */
#define USB_DEVICE_SYMPHONY_82C101	0x0001		/* 82C101 */
#define USB_DEVICE_SYMPHONY_82C103	0x0103		/* 82C103 */
#define USB_DEVICE_SYMPHONY_82C105	0x0105		/* 82C105 */
#define USB_DEVICE_SYMPHONY2_82C101	0x0001		/* 82C101 */
#define USB_DEVICE_SYMPHONY_83C553	0x0565		/* 83C553 USB-ISA Bridge */

/* System Base products */
#define USB_DEVICE_SYSTEMBASE_SB16C1054	0x0004		/* SB16C1054 UARTs */
#define USB_DEVICE_SYSTEMBASE_SB16C1058	0x0008		/* SB16C1058 UARTs */

/* Schneider & Koch (really SysKonnect) products */
#define USB_DEVICE_SCHNEIDERKOCH_SKNET_FDDI	0x4000		/* SK-NET FDDI-xP */
#define USB_DEVICE_SCHNEIDERKOCH_SKNET_GE	0x4300		/* SK-NET GE */
#define USB_DEVICE_SCHNEIDERKOCH_SK9821v2	0x4320		/* SK-9821 v2.0 */
#define USB_DEVICE_SCHNEIDERKOCH_SK_9DX1	0x4400		/* SK-NET SK-9DX1 Gigabit Ethernet */
/* These next two are are really subsystem IDs */
#define USB_DEVICE_SCHNEIDERKOCH_SK_9D21	0x4421		/* SK-9D21 1000BASE-T */
#define USB_DEVICE_SCHNEIDERKOCH_SK_9D41	0x4441		/* SK-9D41 1000BASE-X */

#define USB_DEVICE_SCHNEIDERKOCH_SK_9SXX	0x9000		/* SK-9Sxx Gigabit Ethernet */
/* This next entry is used for both single-port (SK-9E21D) and dual-port
 * (SK-9E22) gig-e based on Marvell Yukon-2, with USB revision 0x17 for
 * the single-port and 0x12 for the dual-port.
 */
#define USB_DEVICE_SCHNEIDERKOCH_SK_9E21	0x9e00		/* SK-9E21D/SK-9E22 1000base-T */

/* Tamarack Microelectronics */
#define USB_DEVICE_TAMARACK_TC9021	0x1021		/* TC9021 Gigabit Ethernet */
#define USB_DEVICE_TAMARACK_TC9021_ALT	0x9021		/* TC9021 Gigabit Ethernet (alt ID) */

/* Tandem Computers */
#define USB_DEVICE_TANDEM_SERVERNETII	0x0005		/* ServerNet II VIA Adapter */

/* Tekram Technology products (1st USB Vendor ID) */
#define USB_DEVICE_TEKRAM_DC290	0xdc29		/* DC-290(M) */

/* Tekram Technology products (2nd USB Vendor ID) */
#define USB_DEVICE_TEKRAM2_DC690C	0x690c		/* DC-690C */
#define USB_DEVICE_TEKRAM2_DC315	0x0391		/* DC-315/DC-395 */

/* Texas Instruments products */
#define USB_DEVICE_TI_TLAN	0x0500		/* TLAN */
#define USB_DEVICE_TI_TVP4020	0x3d07		/* TVP4020 Permedia 2 */
#define USB_DEVICE_TI_TSB12LV21	0x8000		/* TSB12LV21 IEEE 1394 Host Controller */
#define USB_DEVICE_TI_TSB12LV22	0x8009		/* TSB12LV22 IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB4450LYNX	0x8011		/* USB4450 IEEE 1394 Host Controller w/ USB-CardBus Bridge */
#define USB_DEVICE_TI_USB4410LYNX	0x8017		/* USB4410 IEEE 1394 Host Controller w/ USB-CardBus Bridge */
#define USB_DEVICE_TI_TSB12LV23	0x8019		/* TSB12LV23 IEEE 1394 Host Controller */
#define USB_DEVICE_TI_TSB12LV26	0x8020		/* TSB12LV26 IEEE 1394 Host Controller */
#define USB_DEVICE_TI_TSB43AA22	0x8021		/* TSB43AA22 IEEE 1394 Host Controller */
#define USB_DEVICE_TI_TSB43AA22A	0x8023		/* TSB43AA22/A IEEE 1394 Host Controller */
#define USB_DEVICE_TI_TSB43AA23	0x8024		/* TSB43AA23 IEEE 1394 Host Controller */
#define USB_DEVICE_TI_TSB43AB21	0x8026		/* TSB43AA21 IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB4451LYNX	0x8027		/* USB4451 IEEE 1394 Host Controller w/ USB-CardBus Bridge */
#define USB_DEVICE_TI_USB4510LYNX	0x8029		/* USB4510 IEEE 1394 Host Controller w/ USB-CardBus Bridge */
#define USB_DEVICE_TI_USB4520LYNX	0x802A		/* USB4520 IEEE 1394 Host Controller w/ USB-CardBus Bridge */
#define USB_DEVICE_TI_USB7410LYNX	0x802B		/* USB7[4-6]10 IEEE 1394 Host Controller w/ USB-CardBus Bridge */
#define USB_DEVICE_TI_USB72111CB	0x8031		/* USB7x21/7x11 Cardbus Controller */
#define USB_DEVICE_TI_USB72111FW	0x8032		/* USB7x21/7x11 IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB72111FM	0x8033		/* USB7x21/7x11 Integrated FlashMedia Controller */
#define USB_DEVICE_TI_USB72111SD	0x8034		/* USB7x21/7x11 SD Card Controller */
#define USB_DEVICE_TI_USB72111SM	0x8035		/* USB7x21/7x11 SM Card Controller */
#define USB_DEVICE_TI_USB6515A	0x8036		/* USB6515A Cardbus Controller */
#define USB_DEVICE_TI_USB6515ASM	0x8038		/* USB6515A Cardbus Controller (Smart Card mode) */
#define USB_DEVICE_TI_USBXX12CB	0x8039		/* USBXX12 Cardbus Controller */
#define USB_DEVICE_TI_USBXX12FW	0x803a		/* USBXX12 IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USBXX12FM	0x803b		/* USBXX12 Integrated FlashMedia Controller */
#define USB_DEVICE_TI_USBXX12SD	0x803c		/* USBXX12 Secure Digital Host Controller */
#define USB_DEVICE_TI_USBXX12SM	0x803d		/* USBXX12 Smart Card */
#define USB_DEVICE_TI_ACX100A	0x8400		/* ACX100A 802.11b */
#define USB_DEVICE_TI_ACX100B	0x8401		/* ACX100B 802.11b */
#define USB_DEVICE_TI_ACX111	0x9066		/* ACX111 802.11b/g */
#define USB_DEVICE_TI_USB1130	0xac12		/* USB1130 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1031	0xac13		/* USB1031 USB-PCMCIA Bridge */
#define USB_DEVICE_TI_USB1131	0xac15		/* USB1131 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1250	0xac16		/* USB1250 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1220	0xac17		/* USB1220 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1221	0xac19		/* USB1221 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1210	0xac1a		/* USB1210 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1450	0xac1b		/* USB1450 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1225	0xac1c		/* USB1225 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1251	0xac1d		/* USB1251 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1211	0xac1e		/* USB1211 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1251B	0xac1f		/* USB1251B USB-CardBus Bridge */
#define USB_DEVICE_TI_USB2030	0xac20		/* USB2030 USB-USB Bridge */
#define USB_DEVICE_TI_USB2050	0xac28		/* USB2050 USB-USB Bridge */
#define USB_DEVICE_TI_USB4450YENTA	0xac40		/* USB4450 USB-CardBus Bridge w/ IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB4410YENTA	0xac41		/* USB4410 USB-CardBus Bridge w/ IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB4451YENTA	0xac42		/* USB4451 USB-CardBus Bridge w/ IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB4510YENTA	0xac44		/* USB4510 USB-CardBus Bridge w/ IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB4520YENTA	0xac46		/* USB4520 USB-CardBus Bridge w/ IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB7510YENTA	0xac47		/* USB7510 USB-CardBus Bridge w/ IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB7610YENTA	0xac48		/* USB7610 USB-CardBus Bridge w/ IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB7410YENTA	0xac49		/* USB7410 USB-CardBus Bridge w/ IEEE 1394 Host Controller */
#define USB_DEVICE_TI_USB7610SM	0xac4A		/* USB7610 USB-CardBus Bridge (Smart Card Mode) */
#define USB_DEVICE_TI_USB7410SD	0xac4B		/* USB7[46]10 USB-CardBus Bridge (SD/MMC Mode) */
#define USB_DEVICE_TI_USB7410MS	0xac4C		/* USB7[46]10 USB-CardBus Bridge (Memory Stick Mode) */
#define USB_DEVICE_TI_USB1410	0xac50		/* USB1410 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1420	0xac51		/* USB1420 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1451	0xac52		/* USB1451 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1421	0xac53		/* USB1421 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1620	0xac54		/* USB1620 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1520	0xac55		/* USB1520 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1510	0xac56		/* USB1510 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1530	0xac57		/* USB1530 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB1515	0xac58		/* USB1515 USB-CardBus Bridge */
#define USB_DEVICE_TI_USB2040	0xac60		/* USB2040 USB-DSP Bridge */
#define USB_DEVICE_TI_USB7420YENTA	0xac8e		/* USB7420 USB-Cardbus Bridge w/ IEEE 1394 Host Controller */

/* Titan Electronics products */

#define USB_DEVICE_TITAN_VSCOM_USB010L	0x8001		/* USB-010L */
#define USB_DEVICE_TITAN_VSCOM_USB100L	0x8010		/* USB-100L */
#define USB_DEVICE_TITAN_VSCOM_USB110L	0x8011		/* USB-110L */
#define USB_DEVICE_TITAN_VSCOM_USB200L	0x8020		/* USB-200L */
#define USB_DEVICE_TITAN_VSCOM_USB210L	0x8021		/* USB-210L */
#define USB_DEVICE_TITAN_VSCOM_USB200LI	0x8028		/* USB-200Li */
#define USB_DEVICE_MOLEX_VSCOM_USB400L	0x8040		/* USB-400L */
#define USB_DEVICE_TITAN_VSCOM_USB800L	0x8080		/* USB-800L */
#define USB_DEVICE_TITAN_VSCOM_USB011H	0x8403		/* USB-011H */
#define USB_DEVICE_TITAN_VSCOM_USBx10H	0xa000		/* USB-x10H */
#define USB_DEVICE_TITAN_VSCOM_USB100H	0xa001		/* USB-100H */
#define USB_DEVICE_TITAN_VSCOM_USB800H	0xa003		/* USB-800H */
#define USB_DEVICE_TITAN_VSCOM_USB800H_1	0xa004		/* USB-800H_1 */
#define USB_DEVICE_TITAN_VSCOM_USB200H	0xa005		/* USB-200H */
#define USB_DEVICE_TITAN_VSCOM_USB010HV2	0xe001		/* USB-010HV2 */
#define USB_DEVICE_TITAN_VSCOM_USB200HV2	0xe020		/* USB-200HV2 */


/* Toshiba America products */
#define USB_DEVICE_TOSHIBA_R4X00	0x0009		/* R4x00 Host-USB Bridge */
#define USB_DEVICE_TOSHIBA_TC35856F	0x0020		/* TC35856F ATM (\"Meteor\") */

/* Toshiba products */
#define USB_DEVICE_TOSHIBA2_PORTEGE	0x0001		/* Portege Notebook */
#define USB_DEVICE_TOSHIBA2_PICCOLO	0x0101		/* Piccolo IDE Controller */
#define USB_DEVICE_TOSHIBA2_PICCOLO2	0x0102		/* Piccolo 2 IDE Controller */
#define USB_DEVICE_TOSHIBA2_PICCOLO3	0x0103		/* Piccolo 3 IDE Controller */
#define USB_DEVICE_TOSHIBA2_PICCOLO5	0x0105		/* Piccolo 5 IDE Controller */
#define USB_DEVICE_TOSHIBA2_HOST	0x0601		/* Host Bridge/Controller */
#define USB_DEVICE_TOSHIBA2_ISA	0x0602		/* USB-ISA Bridge */
#define USB_DEVICE_TOSHIBA2_ToPIC95	0x0603		/* ToPIC95 USB-CardBus Bridge */
#define USB_DEVICE_TOSHIBA2_ToPIC95B	0x060a		/* ToPIC95B USB-CardBus Bridge */
#define USB_DEVICE_TOSHIBA2_ToPIC97	0x060f		/* ToPIC97 USB-CardBus Bridge */
#define USB_DEVICE_TOSHIBA2_SANREMO	0x0618		/* SanRemo? Triangle Host Bridge */
#define USB_DEVICE_TOSHIBA2_SMCARD	0x0804		/* Smart Media Controller */
#define USB_DEVICE_TOSHIBA2_SDCARD	0x0805		/* Secure Digital Card Controller Type-A */
#define USB_DEVICE_TOSHIBA2_ToPIC100	0x0617		/* ToPIC100 USB-CardBus Bridge */
#define USB_DEVICE_TOSHIBA2_OBOE	0x0701		/* Fast Infrared Type O */
#define USB_DEVICE_TOSHIBA2_DONAUOBOE	0x0d01		/* Fast Infrared Type DO */

/* Transmeta products */
#define USB_DEVICE_TRANSMETA_TM8000NB	0x0061		/* TM8000 Integrated North Bridge */
#define USB_DEVICE_TRANSMETA_NORTHBRIDGE	0x0295		/* Virtual North Bridge */
#define USB_DEVICE_TRANSMETA_LONGRUN	0x0395		/* LongRun North Bridge */
#define USB_DEVICE_TRANSMETA_SDRAM	0x0396		/* SDRAM Controller */
#define USB_DEVICE_TRANSMETA_BIOS_SCRATCH	0x0397		/* BIOS Scratchpad */

/* Trident products */
#define USB_DEVICE_TRIDENT_4DWAVE_DX	0x2000		/* 4DWAVE DX */
#define USB_DEVICE_TRIDENT_4DWAVE_NX	0x2001		/* 4DWAVE NX */
#define USB_DEVICE_TRIDENT_CYBERBLADE_I7	0x8420		/* CyberBlade i7 */
#define USB_DEVICE_TRIDENT_TGUI_9320	0x9320		/* TGUI 9320 */
#define USB_DEVICE_TRIDENT_TGUI_9350	0x9350		/* TGUI 9350 */
#define USB_DEVICE_TRIDENT_TGUI_9360	0x9360		/* TGUI 9360 */
#define USB_DEVICE_TRIDENT_CYBER_9397	0x9397		/* CYBER 9397 */
#define USB_DEVICE_TRIDENT_CYBER_9397DVD	0x939a		/* CYBER 9397DVD */
#define USB_DEVICE_TRIDENT_CYBER_9525	0x9525		/* CYBER 9525 */
#define USB_DEVICE_TRIDENT_TGUI_9420	0x9420		/* TGUI 9420 */
#define USB_DEVICE_TRIDENT_TGUI_9440	0x9440		/* TGUI 9440 */
#define USB_DEVICE_TRIDENT_TGUI_9660	0x9660		/* TGUI 9660 */
#define USB_DEVICE_TRIDENT_TGUI_9680	0x9680		/* TGUI 9680 */
#define USB_DEVICE_TRIDENT_TGUI_9682	0x9682		/* TGUI 9682 */
#define USB_DEVICE_TRIDENT_CYBERBLADE	0x9910		/* CyberBlade */

/* Triones Technologies products */
/* The 366 and 370 controllers have the same product ID */
#define USB_DEVICE_TRIONES_HPT343	0x0003		/* HPT343/345 IDE Controller */
#define USB_DEVICE_TRIONES_HPT366	0x0004		/* HPT366/370/372 IDE Controller */
#define USB_DEVICE_TRIONES_HPT372A	0x0005		/* HPT372A IDE Controller */
#define USB_DEVICE_TRIONES_HPT302	0x0006		/* HPT302 IDE Controller */
#define USB_DEVICE_TRIONES_HPT371	0x0007		/* HPT371 IDE Controller */
#define USB_DEVICE_TRIONES_HPT374	0x0008		/* HPT374 IDE Controller */
#define USB_DEVICE_TRIONES_HPT372N	0x0009		/* HPT372N IDE Controller */
#define USB_DEVICE_TRIONES_ROCKETRAID_2310	0x2310		/* RocketRAID 2310 RAID card */
#define USB_DEVICE_TRIONES_ROCKETRAID_2720	0x2720		/* RocketRAID 2720 RAID card */

/* TriTech Microelectronics products*/
#define USB_DEVICE_TRITECH_TR25202	0xfc02		/* Pyramid3D TR25202 */

/* Tseng Labs products */
#define USB_DEVICE_TSENG_ET4000_W32P_A	0x3202		/* ET4000w32p rev A */
#define USB_DEVICE_TSENG_ET4000_W32P_B	0x3205		/* ET4000w32p rev B */
#define USB_DEVICE_TSENG_ET4000_W32P_C	0x3206		/* ET4000w32p rev C */
#define USB_DEVICE_TSENG_ET4000_W32P_D	0x3207		/* ET4000w32p rev D */
#define USB_DEVICE_TSENG_ET6000	0x3208		/* ET6000 */

/* Turtle Beach products */
#define USB_DEVICE_TURTLE_BEACH_SANTA_CRUZ	0x3357		/* Santa Cruz */

/* UMC products */
#define USB_DEVICE_UMC_UM82C881	0x0001		/* UM82C881 486 Chipset */
#define USB_DEVICE_UMC_UM82C886	0x0002		/* UM82C886 USB-ISA Bridge */
#define USB_DEVICE_UMC_UM8673F	0x0101		/* UM8673F EIDE Controller */
#define USB_DEVICE_UMC_UM8881	0x0881		/* UM8881 HB4 486 USB Chipset */
#define USB_DEVICE_UMC_UM82C891	0x0891		/* UM82C891 */
#define USB_DEVICE_UMC_UM886A	0x1001		/* UM886A */
#define USB_DEVICE_UMC_UM8886BF	0x673a		/* UM8886BF */
#define USB_DEVICE_UMC_UM8710	0x8710		/* UM8710 */
#define USB_DEVICE_UMC_UM8886	0x886a		/* UM8886 */
#define USB_DEVICE_UMC_UM8881F	0x8881		/* UM8881F USB-Host Bridge */
#define USB_DEVICE_UMC_UM8886F	0x8886		/* UM8886F USB-ISA Bridge */
#define USB_DEVICE_UMC_UM8886A	0x888a		/* UM8886A */
#define USB_DEVICE_UMC_UM8891A	0x8891		/* UM8891A */
#define USB_DEVICE_UMC_UM9017F	0x9017		/* UM9017F */
#define USB_DEVICE_UMC_UM8886N	0xe88a		/* UM8886N */
#define USB_DEVICE_UMC_UM8891N	0xe891		/* UM8891N */

/* ULSI Systems products */
#define USB_DEVICE_ULSI_US201	0x0201		/* US201 */

/* US Robotics products */
#define USB_DEVICE_USR_3C2884A	0x1007		/* 56K Voice Internal USB Modem (WinModem) */
#define USB_DEVICE_USR_3CP5609	0x1008		/* 3CP5609 USB 16550 Modem */
#define USB_DEVICE_USR2_USR997902	0x0116		/* USR997902 Gigabit Ethernet */
#define USB_DEVICE_USR2_2415	0x3685		/* Wireless USB-PCMCIA Adapter */

/* V3 Semiconductor products */
#define USB_DEVICE_V3_V292PBCPSC	0x0010		/* V292PBCPSC Am29K Local Bus to USB Bridge */
#define USB_DEVICE_V3_V292PBC	0x0292		/* V292PBC AMD290x0 Host-USB Bridge */
#define USB_DEVICE_V3_V960PBC	0x0960		/* V960PBC i960 Host-USB Bridge */
#define USB_DEVICE_V3_V96DPC	0xc960		/* V96DPC i960 (Dual) Host-USB Bridge */

/* VIA Technologies products, from http://www.via.com.tw/ */
#define USB_DEVICE_VIATECH_VT6305	0x0130		/* VT6305 IEEE 1394 Host Controller */
#define USB_DEVICE_VIATECH_K8M800_0	0x0204		/* K8M800 Host */
#define USB_DEVICE_VIATECH_K8T890_0	0x0238		/* K8T890 Host */
#define USB_DEVICE_VIATECH_KT880	0x0269		/* KT880 CPU to USB Bridge */
#define USB_DEVICE_VIATECH_K8HTB_0	0x0282		/* K8HTB Host */
#define USB_DEVICE_VIATECH_VT8363_HB	0x0305		/* VT8363 (Apollo KT133) Host Bridge */
#define USB_DEVICE_VIATECH_VT3351_HB_0351	0x0351		/* VT3351 Host Bridge */
#define USB_DEVICE_VIATECH_VT8371_HB	0x0391		/* VT8371 (Apollo KX133) Host Bridge */
#define USB_DEVICE_VIATECH_VX900_HB	0x0410		/* VX900 Host Bridge */
#define USB_DEVICE_VIATECH_VT8501_MVP4	0x0501		/* VT8501 (Apollo MVP4) Host Bridge */
#define USB_DEVICE_VIATECH_VT82C505	0x0505		/* VT82C505 (Pluto) */
#define USB_DEVICE_VIATECH_VT82C561	0x0561		/* VT82C561 */
#define USB_DEVICE_VIATECH_VT82C586A_IDE	0x0571		/* VT82C586A IDE Controller */
#define USB_DEVICE_VIATECH_VT82C576	0x0576		/* VT82C576 3V */
#define USB_DEVICE_VIATECH_CX700_IDE	0x0581		/* CX700 IDE Controller */
#define USB_DEVICE_VIATECH_VT82C580VP	0x0585		/* VT82C580 (Apollo VP) Host-USB Bridge */
#define USB_DEVICE_VIATECH_VT82C586_ISA	0x0586		/* VT82C586 USB-ISA Bridge */
#define USB_DEVICE_VIATECH_VT8237A_SATA	0x0591		/* VT8237A Integrated SATA Controller */
#define USB_DEVICE_VIATECH_VT82C595	0x0595		/* VT82C595 (Apollo VP2) Host-USB Bridge */
#define USB_DEVICE_VIATECH_VT82C596A	0x0596		/* VT82C596A USB-ISA Bridge */
#define USB_DEVICE_VIATECH_VT82C597	0x0597		/* VT82C597 (Apollo VP3) Host-USB Bridge */
#define USB_DEVICE_VIATECH_VT82C598USB	0x0598		/* VT82C598 (Apollo MVP3) Host-USB Bridge */
#define USB_DEVICE_VIATECH_VT8605USB	0x0605		/* VT8605 (Apollo ProMedia 133) Host-USB Bridge */
#define USB_DEVICE_VIATECH_VT82C686A_ISA	0x0686		/* VT82C686A USB-ISA Bridge */
#define USB_DEVICE_VIATECH_VT82C691	0x0691		/* VT82C691 (Apollo Pro) Host-USB */
#define USB_DEVICE_VIATECH_VT82C693	0x0693		/* VT82C693 (Apollo Pro Plus) Host-USB */
#define USB_DEVICE_VIATECH_VT86C926	0x0926		/* VT86C926 Amazon USB-Ethernet Controller */
#define USB_DEVICE_VIATECH_VT82C570M	0x1000		/* VT82C570M (Apollo) Host-USB Bridge */
#define USB_DEVICE_VIATECH_VT82C570MV	0x1006		/* VT82C570M (Apollo) USB-ISA Bridge */
#define USB_DEVICE_VIATECH_KT880_1	0x1269		/* KT880 CPU to USB Bridge */
#define USB_DEVICE_VIATECH_VT3351_HB_1351	0x1351		/* VT3351 Host Bridge */
#define USB_DEVICE_VIATECH_VT82C586_IDE	0x1571		/* VT82C586 IDE Controller */
#define USB_DEVICE_VIATECH_VT82C595_2	0x1595		/* VT82C595 (Apollo VP2) Host-USB Bridge */
#define USB_DEVICE_VIATECH_KT880_2	0x2269		/* KT880 CPU to USB Bridge */
#define USB_DEVICE_VIATECH_VT3351_HB_2351	0x2351		/* VT3351 Host Bridge */
#define USB_DEVICE_VIATECH_VT8251_PPB_287A	0x287a		/* VT8251 USB-USB Bridge */
#define USB_DEVICE_VIATECH_VT8251_USBE1	0x287c		/* VT8251 USBE Root Port1 */
#define USB_DEVICE_VIATECH_VT8251_USBE2	0x287d		/* VT8251 USBE Root Port2 */
#define USB_DEVICE_VIATECH_VT8251_VLINK	0x287e		/* VT8251 Ultra VLINK Controller */
#define USB_DEVICE_VIATECH_VT83C572	0x3038		/* VT83C572 USB Controller */
#define USB_DEVICE_VIATECH_VT82C586_PWR	0x3040		/* VT82C586 Power Management Controller */
#define USB_DEVICE_VIATECH_VT3043	0x3043		/* VT3043 (Rhine) 10/100 Ethernet */
#define USB_DEVICE_VIATECH_VT6306	0x3044		/* VT6306 IEEE 1394 Host Controller */
#define USB_DEVICE_VIATECH_VT6105M	0x3053		/* VT6105M (Rhine III) 10/100 Ethernet */
#define USB_DEVICE_VIATECH_VT82C686A_SMB	0x3057		/* VT82C686A SMBus Controller */
#define USB_DEVICE_VIATECH_VT82C686A_AC97	0x3058		/* VT82C686A AC-97 Audio Controller */
#define USB_DEVICE_VIATECH_VT8233_AC97	0x3059		/* VT8233/VT8235 AC-97 Audio Controller */
#define USB_DEVICE_VIATECH_VT6102	0x3065		/* VT6102 (Rhine II) 10/100 Ethernet */
#define USB_DEVICE_VIATECH_VT82C686A_MC97	0x3068		/* VT82C686A MC-97 Modem Controller */
#define USB_DEVICE_VIATECH_VT8233	0x3074		/* VT8233 USB-ISA Bridge */
#define USB_DEVICE_VIATECH_VT8366	0x3099		/* VT8366 (Apollo KT266) CPU-USB Bridge */
#define USB_DEVICE_VIATECH_VT8653	0x3101		/* VT8653 (Apollo Pro 266T) CPU-USB Bridge */
#define USB_DEVICE_VIATECH_VT8237_EHCI	0x3104		/* VT8237 EHCI USB Controller */
#define USB_DEVICE_VIATECH_VT6105	0x3106		/* VT6105 (Rhine III) 10/100 Ethernet */
#define USB_DEVICE_VIATECH_VT612X	0x3119		/* VT612X (Velocity) 10/100/1000 Ethernet */
#define USB_DEVICE_VIATECH_VT8623_VGA	0x3122		/* VT8623 (Apollo CLE266) VGA Controller */
#define USB_DEVICE_VIATECH_VT8623	0x3123		/* VT8623 (Apollo CLE266) CPU-USB Bridge */
#define USB_DEVICE_VIATECH_VT8233A	0x3147		/* VT8233A USB-ISA Bridge */
#define USB_DEVICE_VIATECH_VT8237_SATA	0x3149		/* VT8237 Integrated SATA Controller */
#define USB_DEVICE_VIATECH_VT6410_RAID	0x3164		/* VT6410 ATA133 RAID Controller */
#define USB_DEVICE_VIATECH_K8HTB	0x3188		/* K8HTB Host */
#define USB_DEVICE_VIATECH_VT6421_RAID	0x3249		/* VT6421 Serial RAID Controller */
#define USB_DEVICE_VIATECH_VT3314_IG	0x3344		/* VT3314 CN900 UniChrome Integrated Graphics */
#define USB_DEVICE_VIATECH_VT8237R_SATA	0x3349		/* VT8237R Integrated SATA Controller */
#define USB_DEVICE_VIATECH_VT3351_HB_3351	0x3351		/* VT3351 Host Bridge */
#define USB_DEVICE_VIATECH_KT880_3	0x3269		/* KT880 CPU to USB Bridge */
#define USB_DEVICE_VIATECH_VT8235	0x3177		/* VT8235 (Apollo KT400) USB-ISA Bridge */
#define USB_DEVICE_VIATECH_VT8377	0x3189		/* VT8377 Apollo KT400 CPU to USB Bridge */
#define USB_DEVICE_VIATECH_VT8378	0x3205		/* VT8378 Apollo KM400 CPU to USB Bridge */
#define USB_DEVICE_VIATECH_VT8237	0x3227		/* VT8237 USB-LPC Bridge */
#define USB_DEVICE_VIATECH_VT8251	0x3287		/* VT8251 USB-LPC Bridge */
#define USB_DEVICE_VIATECH_VT8237A_HDA	0x3288		/* VT8237A/VT8251 High Definition Audio Controller */
#define USB_DEVICE_VIATECH_VT8237A_ISA	0x3337		/* VT8237A/VT82C586A USB-ISA Bridge */
#define USB_DEVICE_VIATECH_VT8237S_ISA	0x3372		/* VT8237S USB-ISA Bridge */
#define USB_DEVICE_VIATECH_VT8237A_PPB	0x337a		/* VT8237A USB-USB Bridge */
#define USB_DEVICE_VIATECH_VT8237A_HB	0x337b		/* VT8237A Host Bridge */
#define USB_DEVICE_VIATECH_KT880_4	0x4269		/* KT880 CPU to USB Bridge */
#define USB_DEVICE_VIATECH_VT3351_HB_4351	0x4351		/* VT3351 Host Bridge */
#define USB_DEVICE_VIATECH_CX700M2_IDE	0x5324		/* CX700M2/VX700 IDE Controller */
#define USB_DEVICE_VIATECH_VT8237A_SATA_2	0x5337		/* VT8237A Integrated SATA Controller */
#define USB_DEVICE_VIATECH_VT3351_IOAPIC	0x5351		/* VT3351 I/O APIC Interrupt Controller */
#define USB_DEVICE_VIATECH_VT8237S_SATA	0x5372		/* VT8237S Integrated SATA Controller */
#define USB_DEVICE_VIATECH_VT86C100A	0x6100		/* VT86C100A (Rhine-II) 10/100 Ethernet */
#define USB_DEVICE_VIATECH_VT8251_SATA	0x6287		/* VT8251 Integrated SATA Controller */
#define USB_DEVICE_VIATECH_VT8378_IG	0x7205		/* VT8378 KM400 UniChrome Integrated Graphics */
#define USB_DEVICE_VIATECH_KT880_5	0x7269		/* KT880 CPU to USB Bridge */
#define USB_DEVICE_VIATECH_VT3351_HB_7351	0x7351		/* VT3351 Host Bridge */
#define USB_DEVICE_VIATECH_VT8231	0x8231		/* VT8231 USB-ISA Bridge */
#define USB_DEVICE_VIATECH_VT8231_PWR	0x8235		/* VT8231 Power Management Controller */
#define USB_DEVICE_VIATECH_VT8363_PPB	0x8305		/* VT8363 (Apollo KT133) USB to AGP Bridge */
#define USB_DEVICE_VIATECH_CX700	0x8324		/* CX700 USB-LPC Bridge */
#define USB_DEVICE_VIATECH_VX800	0x8353		/* VX800/VX820 USB-LPC Bridge */
#define USB_DEVICE_VIATECH_VT8371_PPB	0x8391		/* VT8371 (Apollo KX133) USB-USB Bridge */
#define USB_DEVICE_VIATECH_VT8501AGP	0x8501		/* VT8501 (Apollo MVP4) CPU-AGP Bridge */
#define USB_DEVICE_VIATECH_VT82C597AGP	0x8597		/* VT82C597 (Apollo VP3) CPU-AGP Bridge */
#define USB_DEVICE_VIATECH_VT82C598AGP	0x8598		/* VT82C598 (Apollo MVP3) CPU-AGP Bridge */
#define USB_DEVICE_VIATECH_VT8605AGP	0x8605		/* VT8605 (Apollo ProMedia 133) Host-AGP Bridge */
#define USB_DEVICE_VIATECH_VX900_IDE	0x9001		/* VX900 IDE Controller */
#define USB_DEVICE_VIATECH_K8T890_PPB_A238	0xa238		/* K8T890 USB-USB Bridge */
#define USB_DEVICE_VIATECH_VT8633AGP	0xb091		/* VT8633 (Apollo Pro 266) CPU-AGP Bridge */
#define USB_DEVICE_VIATECH_VT8366AGP	0xb099		/* VT8366 (Apollo KT266) CPU-AGP Bridge */
#define USB_DEVICE_VIATECH_VT8377AGP	0xb168		/* VT8377 CPU-AGP Bridge */
#define USB_DEVICE_VIATECH_K8HTB_AGP	0xb188		/* K8HTB AGP */
#define USB_DEVICE_VIATECH_VT8377CEAGP	0xb198		/* VT8377CE CPU-AGP Bridge */
#define USB_DEVICE_VIATECH_VT3237_PPB	0xb999		/* K8T890 North / VT8237 South USB-USB Bridge */
#define USB_DEVICE_VIATECH_K8T890_PPB_C238	0xc238		/* K8T890 USB-USB Bridge */
#define USB_DEVICE_VIATECH_K8T890_PPB_D238	0xd238		/* K8T890 USB-USB Bridge */
#define USB_DEVICE_VIATECH_K8T890_PPB_E238	0xe238		/* K8T890 USB-USB Bridge */
#define USB_DEVICE_VIATECH_K8T890_PPB_F238	0xf238		/* K8T890 USB-USB Bridge */

/* VirtualBox products */
#define USB_DEVICE_VIRTUALBOX_GRAPHICS	0xbeef		/* Graphics */
#define USB_DEVICE_VIRTUALBOX_GUEST	0xcafe		/* Guest Service */

/* Vortex Computer Systems products */
#define USB_DEVICE_VORTEX_GDT_60x0	0x0000		/* GDT6000/6020/6050 */
#define USB_DEVICE_VORTEX_GDT_6000B	0x0001		/* GDT6000B/6010 */
#define USB_DEVICE_VORTEX_GDT_6x10	0x0002		/* GDT6110/6510 */
#define USB_DEVICE_VORTEX_GDT_6x20	0x0003		/* GDT6120/6520 */
#define USB_DEVICE_VORTEX_GDT_6530	0x0004		/* GDT6530 */
#define USB_DEVICE_VORTEX_GDT_6550	0x0005		/* GDT6550 */
#define USB_DEVICE_VORTEX_GDT_6x17	0x0006		/* GDT6117/6517 */
#define USB_DEVICE_VORTEX_GDT_6x27	0x0007		/* GDT6127/6527 */
#define USB_DEVICE_VORTEX_GDT_6537	0x0008		/* GDT6537 */
#define USB_DEVICE_VORTEX_GDT_6557	0x0009		/* GDT6557/6557-ECC */
#define USB_DEVICE_VORTEX_GDT_6x15	0x000a		/* GDT6115/6515 */
#define USB_DEVICE_VORTEX_GDT_6x25	0x000b		/* GDT6125/6525 */
#define USB_DEVICE_VORTEX_GDT_6535	0x000c		/* GDT6535 */
#define USB_DEVICE_VORTEX_GDT_6555	0x000d		/* GDT6555/6555-ECC */
#define USB_DEVICE_VORTEX_GDT_6x17RP	0x0100		/* GDT6[15]17RP */
#define USB_DEVICE_VORTEX_GDT_6x27RP	0x0101		/* GDT6[15]27RP */
#define USB_DEVICE_VORTEX_GDT_6537RP	0x0102		/* GDT6537RP */
#define USB_DEVICE_VORTEX_GDT_6557RP	0x0103		/* GDT6557RP */
#define USB_DEVICE_VORTEX_GDT_6x11RP	0x0104		/* GDT6[15]11RP */
#define USB_DEVICE_VORTEX_GDT_6x21RP	0x0105		/* GDT6[15]21RP */
#define USB_DEVICE_VORTEX_GDT_6x17RD	0x0110		/* GDT6[15]17RD */
#define USB_DEVICE_VORTEX_GDT_6x27RD	0x0111		/* GDT6[5]127RD */
#define USB_DEVICE_VORTEX_GDT_6537RD	0x0112		/* GDT6537RD */
#define USB_DEVICE_VORTEX_GDT_6557RD	0x0113		/* GDT6557RD */
#define USB_DEVICE_VORTEX_GDT_6x11RD	0x0114		/* GDT6[15]11RD */
#define USB_DEVICE_VORTEX_GDT_6x21RD	0x0115		/* GDT6[15]21RD */
#define USB_DEVICE_VORTEX_GDT_6x18RD	0x0118		/* GDT6[156]18RD */
#define USB_DEVICE_VORTEX_GDT_6x28RD	0x0119		/* GDT6[156]28RD */
#define USB_DEVICE_VORTEX_GDT_6x38RD	0x011a		/* GDT6[56]38RD */
#define USB_DEVICE_VORTEX_GDT_6x58RD	0x011b		/* GDT6[56]58RD */
#define USB_DEVICE_VORTEX_GDT_6x17RP2	0x0120		/* GDT6[15]17RP2 */
#define USB_DEVICE_VORTEX_GDT_6x27RP2	0x0121		/* GDT6[15]27RP2 */
#define USB_DEVICE_VORTEX_GDT_6537RP2	0x0123		/* GDT6537RP2 */
#define USB_DEVICE_VORTEX_GDT_6x11RP2	0x0124		/* GDT6[15]11RP2 */
#define USB_DEVICE_VORTEX_GDT_6x21RP2	0x0125		/* GDT6[15]21RP2 */
#define USB_DEVICE_VORTEX_GDT_6x13RS	0x0136		/* GDT6513RS */
#define USB_DEVICE_VORTEX_GDT_6x23RS	0x0137		/* GDT6523RS */
#define USB_DEVICE_VORTEX_GDT_6518RS	0x0138		/* GDT6518RS */
#define USB_DEVICE_VORTEX_GDT_6x28RS	0x0139		/* GDT6x28RS */
#define USB_DEVICE_VORTEX_GDT_6x38RS	0x013a		/* GDT6x38RS */
#define USB_DEVICE_VORTEX_GDT_6x58RS	0x013b		/* GDT6x58RS */
#define USB_DEVICE_VORTEX_GDT_6x33RS	0x013c		/* GDT6x33RS */
#define USB_DEVICE_VORTEX_GDT_6x43RS	0x013d		/* GDT6x43RS */
#define USB_DEVICE_VORTEX_GDT_6x53RS	0x013e		/* GDT6x53RS */
#define USB_DEVICE_VORTEX_GDT_6x63RS	0x013f		/* GDT6x63RS */
#define USB_DEVICE_VORTEX_GDT_7x13RN	0x0166		/* GDT7x13RN */
#define USB_DEVICE_VORTEX_GDT_7x23RN	0x0167		/* GDT7x23RN */
#define USB_DEVICE_VORTEX_GDT_7x18RN	0x0168		/* GDT7[156]18RN */
#define USB_DEVICE_VORTEX_GDT_7x28RN	0x0169		/* GDT7[156]28RN */
#define USB_DEVICE_VORTEX_GDT_7x38RN	0x016a		/* GDT7[56]38RN */
#define USB_DEVICE_VORTEX_GDT_7x58RN	0x016b		/* GDT7[56]58RN */
#define USB_DEVICE_VORTEX_GDT_7x43RN	0x016d		/* GDT7[56]43RN */
#define USB_DEVICE_VORTEX_GDT_7x53RN	0x016E		/* GDT7x53RN */
#define USB_DEVICE_VORTEX_GDT_7x63RN	0x016F		/* GDT7x63RN */
#define USB_DEVICE_VORTEX_GDT_4x13RZ	0x01D6		/* GDT4x13RZ */
#define USB_DEVICE_VORTEX_GDT_4x23RZ	0x01D7		/* GDT4x23RZ */
#define USB_DEVICE_VORTEX_GDT_8x13RZ	0x01F6		/* GDT8x13RZ */
#define USB_DEVICE_VORTEX_GDT_8x23RZ	0x01F7		/* GDT8x23RZ */
#define USB_DEVICE_VORTEX_GDT_8x33RZ	0x01FC		/* GDT8x33RZ */
#define USB_DEVICE_VORTEX_GDT_8x43RZ	0x01FD		/* GDT8x43RZ */
#define USB_DEVICE_VORTEX_GDT_8x53RZ	0x01FE		/* GDT8x53RZ */
#define USB_DEVICE_VORTEX_GDT_8x63RZ	0x01FF		/* GDT8x63RZ */
#define USB_DEVICE_VORTEX_GDT_6x19RD	0x0210		/* GDT6[56]19RD */
#define USB_DEVICE_VORTEX_GDT_6x29RD	0x0211		/* GDT6[56]29RD */
#define USB_DEVICE_VORTEX_GDT_7x19RN	0x0260		/* GDT7[56]19RN */
#define USB_DEVICE_VORTEX_GDT_7x29RN	0x0261		/* GDT7[56]29RN */
#define USB_DEVICE_VORTEX_GDT_ICP	0x0300		/* ICP */

/* VLSI products */
#define USB_DEVICE_VLSI_82C592	0x0005		/* 82C592 CPU Bridge */
#define USB_DEVICE_VLSI_82C593	0x0006		/* 82C593 ISA Bridge */
#define USB_DEVICE_VLSI_82C594	0x0007		/* 82C594 Wildcat System Controller */
#define USB_DEVICE_VLSI_82C596597	0x0008		/* 82C596/597 Wildcat ISA Bridge */
#define USB_DEVICE_VLSI_82C541	0x000c		/* 82C541 */
#define USB_DEVICE_VLSI_82C543	0x000d		/* 82C543 */
#define USB_DEVICE_VLSI_82C532	0x0101		/* 82C532 */
#define USB_DEVICE_VLSI_82C534	0x0102		/* 82C534 */
#define USB_DEVICE_VLSI_82C535	0x0104		/* 82C535 */
#define USB_DEVICE_VLSI_82C147	0x0105		/* 82C147 */
#define USB_DEVICE_VLSI_82C975	0x0200		/* 82C975 */
#define USB_DEVICE_VLSI_82C925	0x0280		/* 82C925 */

/* VMware products */
#define USB_DEVICE_VMWARE_VIRTUAL2	0x0405		/* Virtual SVGA II */
#define USB_DEVICE_VMWARE_VIRTUAL	0x0710		/* Virtual SVGA */
#define USB_DEVICE_VMWARE_VMXNET	0x0720		/* Virtual Network */
#define USB_DEVICE_VMWARE_VMSCSI	0x0730		/* Virtual SCSI */
#define USB_DEVICE_VMWARE_VMCI	0x0740		/* Virtual Machine Communication Interface */
#define USB_DEVICE_VMWARE_VMEM	0x0750		/* Virtual 82545EM */
#define USB_DEVICE_VMWARE_VMEB	0x0760		/* Virtual 82546EB */
#define USB_DEVICE_VMWARE_VMUSB	0x0770		/* Virtual USB */
#define USB_DEVICE_VMWARE_VM1394	0x0780		/* Virtual Firewire */
#define USB_DEVICE_VMWARE_VMUSBB	0x0790		/* Virtual USB Bridge */
#define USB_DEVICE_VMWARE_VMUSBE	0x07a0		/* Virtual USB Express Root Port */
#define USB_DEVICE_VMWARE_VMXNET3	0x07b0		/* Virtual Network 3 */
#define USB_DEVICE_VMWARE_PVSCSI	0x07c0		/* PVSCSI */
#define USB_DEVICE_VMWARE_VMI3	0x0801		/* VMI option ROM */

/* Weitek products */
#define USB_DEVICE_WEITEK_P9000	0x9001		/* P9000 */
#define USB_DEVICE_WEITEK_P9100	0x9100		/* P9100 */

/* Western Digital products */
#define USB_DEVICE_WD_WD33C193A	0x0193		/* WD33C193A */
#define USB_DEVICE_WD_WD33C196A	0x0196		/* WD33C196A */
#define USB_DEVICE_WD_WD33C197A	0x0197		/* WD33C197A */
#define USB_DEVICE_WD_WD7193	0x3193		/* WD7193 */
#define USB_DEVICE_WD_WD7197	0x3197		/* WD7197 */
#define USB_DEVICE_WD_WD33C296A	0x3296		/* WD33C296A */
#define USB_DEVICE_WD_WD34C296	0x4296		/* WD34C296 */
#define USB_DEVICE_WD_90C	0xc24a		/* 90C */

/* Winbond Electronics products */
#define USB_DEVICE_WINBOND_W83769F	0x0001		/* W83769F */
#define USB_DEVICE_WINBOND_W83C553F_0	0x0565		/* W83C553F USB-ISA Bridge */
#define USB_DEVICE_WINBOND_W83628F	0x0628		/* W83628F USB-ISA Bridge */
#define USB_DEVICE_WINBOND_W83C553F_1	0x0105		/* W83C553F IDE Controller */
#define USB_DEVICE_WINBOND_W89C840F	0x0840		/* W89C840F 10/100 Ethernet */
#define USB_DEVICE_WINBOND_W89C940F	0x0940		/* W89C940F Ethernet */
#define USB_DEVICE_WINBOND_W89C940F_1	0x5a5a		/* W89C940F Ethernet */
#define USB_DEVICE_WINBOND_W6692	0x6692		/* W6692 ISDN */

/* Workbit products */
#define USB_DEVICE_WORKBIT_NJSC32BI	0x8007		/* NinjaSCSI-32Bi SCSI */
#define USB_DEVICE_WORKBIT_NJATA32BI	0x8008		/* NinjaATA-32Bi IDE */
#define USB_DEVICE_WORKBIT_NJSC32UDE	0x8009		/* NinjaSCSI-32UDE SCSI */
#define USB_DEVICE_WORKBIT_NJSC32BI_KME	0xf007		/* NinjaSCSI-32Bi SCSI (KME) */
#define USB_DEVICE_WORKBIT_NJATA32BI_KME	0xf008		/* NinjaATA-32Bi IDE (KME) */
#define USB_DEVICE_WORKBIT_NJSC32UDE_IODATA	0xf010		/* NinjaSCSI-32UDE SCSI (IODATA) */
#define USB_DEVICE_WORKBIT_NJSC32UDE_LOGITEC	0xf012		/* NinjaSCSI-32UDE SCSI (LOGITEC) */
#define USB_DEVICE_WORKBIT_NJSC32UDE_LOGITEC2	0xf013		/* NinjaSCSI-32UDE SCSI (LOGITEC2) */
#define USB_DEVICE_WORKBIT_NJSC32UDE_BUFFALO	0xf015		/* NinjaSCSI-32UDE SCSI (BUFFALO) */
#define USB_DEVICE_WORKBIT_NPATA32_CF32A	0xf021		/* CF32A CompactFlash Adapter */
#define USB_DEVICE_WORKBIT_NPATA32_CF32A_BUFFALO	0xf024		/* CF32A CF Adapter (BUFFALO) */
#define USB_DEVICE_WORKBIT_NPATA32_KME	0xf02c		/* NPATA-32 IDE (KME) */

/* XenSource products */
#define USB_DEVICE_XENSOURCE_XENPLATFORM	0x0001		/* Xen Platform Device */

/* XGI Technology products */
#define USB_DEVICE_XGI_VOLARI_Z7	0x0020		/* Volari Z7/Z9/Z9s */
#define USB_DEVICE_XGI_VOLARI_Z9M	0x0021		/* Volari Z9m */
#define USB_DEVICE_XGI_VOLARI_Z11	0x0027		/* Volari Z11/Z11M */
#define USB_DEVICE_XGI_VOLARI_V3XT	0x0040		/* Volari V3XT/V5/V8 */
#define USB_DEVICE_XGI_VOLARI_XP10	0x0047		/* Volari XP10 */

/* Xircom products */
/* is the `-3' here just indicating revision 3, or is it really part
   of the device name? */
#define USB_DEVICE_XIRCOM_X3201_3	0x0002		/* X3201-3 Fast Ethernet Controller */
/* this is the device id `indicating 21143 driver compatibility' */
#define USB_DEVICE_XIRCOM_X3201_3_21143	0x0003		/* X3201-3 Fast Ethernet Controller (21143) */
#define USB_DEVICE_XIRCOM_WINGLOBAL	0x000c		/* WinGlobal Modem */
#define USB_DEVICE_XIRCOM_MODEM56	0x0103		/* 56k Modem */

/* Yamaha products */
#define USB_DEVICE_YAMAHA_YMF724	0x0004		/* 724 Audio */
#define USB_DEVICE_YAMAHA_YMF740	0x000a		/* 740 Audio */
#define USB_DEVICE_YAMAHA_YMF740C	0x000c		/* 740C (DS-1) Audio */
#define USB_DEVICE_YAMAHA_YMF724F	0x000d		/* 724F (DS-1) Audio */
#define USB_DEVICE_YAMAHA_YMF744B	0x0010		/* 744 (DS-1S) Audio */
#define USB_DEVICE_YAMAHA_YMF754	0x0012		/* 754 (DS-1E) Audio */

/* Zeinet products */
#define USB_DEVICE_ZEINET_1221	0x0001		/* 1221 */

/* Ziatech products */
#define USB_DEVICE_ZIATECH_ZT8905	0x8905		/* USB-ST32 Bridge */

/* Zoran products */
#define USB_DEVICE_ZORAN_ZR36057	0x6057		/* ZR36057 Multimedia Controller */
#define USB_DEVICE_ZORAN_ZR36120	0x6120		/* ZR36120 Video Controller */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_USB_DEVICE_IDS_H__ */
