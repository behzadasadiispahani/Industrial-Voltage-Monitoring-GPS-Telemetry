/************************************************************
 *
 *				def.h
 *
 *************************************************************/

#ifndef _DEF_H
#define _DEF_H

/****************************
                Defenition
 *****************************/
//#define     PLLx        16
#define     PLLx        16
//#define     Fosc        4000000 * PLLx   /*4MHz * PLL8 Fosc*/
#define     Fosc        7370000 * PLLx   /*29.48MHz * PLL8 Fosc*/
//#define     Fosc        25000000 * PLLx   /*25MHz * PLL4 Fosc*/
#define     FCY         Fosc/4          /*29.48MHz Fcpu*/
//#define     PC_debug
#define     TCY                  1/FCY
#define     MinDelay12Cycles     12        // abour 750nsec
//#define     MinDelay12Cycles    TCY * 12        // abour 750nsec

#define REC_BUFLEN  640 //640 = 32*20 //608 = 32byte * 19 //768
#define SEND_BUFLEN  352 // 352 = 32*11
//#define REC_BUFLEN  608 //608 = 32byte * 19 //768
//#define SEND_BUFLEN  352 // 352 = 32*11



/****************************
                Include
 *****************************/

#include <xc.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <uart.h>
#include <spi.h>
#include <libpic30.h>
//#include "PIC30F4011.h"

/****************************
                Data types
 *****************************/
typedef char Char8;
typedef unsigned char UChar8;
typedef unsigned int UInt16;
typedef unsigned long int UInt32;
typedef unsigned long long int UInt64;

typedef signed char SChar8;
typedef signed int SInt16;
typedef signed long int SInt32;
typedef signed long long int SInt64;

#define             false           0
#define             true            1
#define         ADCSampleCount           40


//typedef float f16;
//typedef double d32;

/****************************
                type defs
 *****************************/



/****************************
                Public var
 *****************************/


/****************************
        fuctions decleration
 *****************************/



#endif		//end if def