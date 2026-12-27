/* 
 * File:   Debug.h
 * Author: Behzad
 *
 * Created on 20 September 2016, 00:56
 */

#ifndef DEBUG_H
#define	DEBUG_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "def.h"
#include "SPIConnection.h"



    SChar8 PC_Debug(UInt16 Value, UInt16* Text);
    SChar8 PC_Debug_SPI_Level(UInt16 Value, UInt16* Text);
    SChar8 PC_Debug_Buffer(UChar8* Buf, UInt16 BufLen);

#ifdef	__cplusplus
}
#endif

#endif	/* DEBUG_H */

