/********************************************************************
 *
 *				PIC30F4011.h
 *
 ********************************************************************/

#ifndef _PIC30F4011_H
#define _PIC30F4011_H


/****************************
                Include
 *****************************/
#include "p30F4011.h"
#include "def.h" 
#include "ENC424J600.h"
#include "ENC424VW.h"
#include "Debug.h"
//#include "Ethernet.h"
#include "AppLayer.h"
#include "DHCP.h"
#include "ExternVars.h"

//_FOSC(CSW_FSCM_OFF & PRI &  XT_PLL16);
//_FOSC(CSW_FSCM_OFF & PRI & XT_PLL4);
_FOSC(CSW_ON_FSCM_OFF & PRI & FRC_PLL16); //FRC_PLL16

_FWDT(WDT_OFF & WDTPSB_16 & WDTPSA_512);
_FBORPOR(PBOR_ON & BORV20 & PWRT_64 & RST_PWMPIN & MCLR_DIS);
//_FBORPOR(PBOR_ON & BORV20 & PWRT_64 & RST_PWMPIN & MCLR_EN);
_FGS(CODE_PROT_OFF & GWRP_OFF);
_FICD(ICS_PGD);




//extern u8 delay100u;

/**
 *     public variable should be define in c files instead of h files.
 *     After that, can redefine it as extern variable in any h files.
       Can't assign any values while redefining it with extern key.
 */



SChar8 PIC30F4011MainInit(void);
SChar8 PIC30F4011Led_blank(void);
//s8 PIC30F4011SPIInit(void);
SChar8 PIC30F4011UARTInit(void);
SChar8 PIC30F4011T23Init(void);
SChar8 PIC30F4011ADCInit(void);
SChar8 PIC30F4011ADCGetData(UChar8 * buf, UInt16 * offset);
SChar8 PIC30F4011CNInit(void);
SChar8 PIC30F4011PWMInit() ;
SChar8 PIC30F4011PWMStart(void) ;



#endif		//end if def


//use Straigh through cable (standard Ethernet cable )