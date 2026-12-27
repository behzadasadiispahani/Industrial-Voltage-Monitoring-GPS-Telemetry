/* 
 * File:   AppLayer.h
 * Author: Behzad
 *
 * Created on 23 October 2016, 16:29
 */

#ifndef APPLAYER_H
#define	APPLAYER_H

#ifdef	__cplusplus
extern "C" {
#endif
#include "def.h"
#include "Debug.h"
#include "ENC424J600.h"
#include "ENC424VW.h"
#include "UDP.h"
#include "DHCP.h"
#include "IP.h"
#include "Ethernet.h"
#include "ExternVars.h"


    //SChar8 AppLayerPreparingDataPacket(UChar8 * buf, UInt16 len, UInt16* offset, UInt16 * wroteCount);

    SChar8 AppLayerStart();
    SChar8 AppLayerCollectingData(UChar8 * buf, UInt16 len, UInt16 * offset,UChar8 no);
    SChar8 AppLayerUploadPacket(UInt16 TxPointer, UInt16 TxLen, UChar8* buf, UInt16* Len, UChar8 Flag);
    SChar8 AppLayerReceivePacket(UChar8* buf, UInt16* Len);
    SChar8 AppLayerSendPacket(UInt16 TxPointer, UInt16 TxLen, UChar8* buf, UInt16* Len, UChar8 Flag);

    SChar8 AppLayerPreparingDataPacket(UChar8* buf, UInt16* Len);

    SChar8 AppLayerPreparingDHCPDiscoverPacket(UChar8* buf, UInt16* Len);
    SChar8 AppLayerPreparingDHCPRequestPacket(UChar8* buf, UInt16* Len);

    SChar8 AppLayerPreparingDHCPARPRespPacket(UChar8* buf, UInt16* Len);
    SChar8 AppLayerPreparingDHCPARPReqPacket(UChar8* buf, UInt16* Len);

    SChar8 AppLayerTranslatePacket(UChar8* buf, UInt16* Count);

#ifdef	__cplusplus
}
#endif

#endif	/* APPLAYER_H */

