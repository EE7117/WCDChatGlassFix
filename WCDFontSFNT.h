// Export the first face of a collection in memory for WebKit's FontFace.
// Standalone .ttf/.otf data is passed through unchanged. Never edit the source.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>

enum { WCD183WebLimit = 64 * 1024 * 1024, WCD183Chunk = 768 * 1024 };

static uint32_t WCD183Read32(const uint8_t *b) {
    return ((uint32_t)b[0]<<24)|((uint32_t)b[1]<<16)|((uint32_t)b[2]<<8)|b[3];
}
static void WCD183Write32(uint8_t *b,uint32_t n) {
    b[0]=(uint8_t)(n>>24);b[1]=(uint8_t)(n>>16);b[2]=(uint8_t)(n>>8);b[3]=(uint8_t)n;
}

// A NULL destination performs a checked sizing pass. Table offsets in a TTC
// are relative to the beginning of the collection, not the face directory.
static size_t WCD183FirstFace(const uint8_t *src,size_t length,uint8_t *dst,size_t capacity) {
    if(!src||length<16||memcmp(src,"ttcf",4))return 0;
    uint32_t version=WCD183Read32(src+4),faces=WCD183Read32(src+8);
    if((version!=0x10000&&version!=0x20000)||!faces||faces>(length-12)/4)return 0;
    size_t offset=WCD183Read32(src+12);
    if(offset<12+4*(size_t)faces||offset>length-12)return 0;
    const uint8_t *base=src+offset;
    if(WCD183Read32(base)!=0x10000&&memcmp(base,"OTTO",4)&&memcmp(base,"true",4))return 0;
    unsigned count=((unsigned)base[4]<<8)|base[5];
    size_t used=12+16*(size_t)count,adjustment=0;
    if(!count||count>4095||used>length-offset||(dst&&capacity<used))return 0;
    if(dst)memcpy(dst,base,used);
    for(unsigned i=0;i<count;i++){
        size_t pos=12+16*(size_t)i;
        const uint8_t *table=base+pos;
        size_t from=WCD183Read32(table+8),bytes=WCD183Read32(table+12);
        if(from>length||bytes>length-from||bytes>WCD183WebLimit-used)return 0;
        size_t padded=(bytes+3)&~(size_t)3;
        if(dst&&padded>capacity-used)return 0;
        if(!memcmp(table,"head",4)){
            if(adjustment||bytes<12)return 0;
            adjustment=used+8;
        }
        if(dst){
            WCD183Write32(dst+pos+8,(uint32_t)used);
            memcpy(dst+used,src+from,bytes);
            memset(dst+used+bytes,0,padded-bytes);
        }
        used+=padded;
    }
    if(!adjustment)return 0;
    if(dst){
        WCD183Write32(dst+adjustment,0);
        uint32_t sum=0;
        for(size_t i=0;i<used;i+=4)sum+=WCD183Read32(dst+i);
        WCD183Write32(dst+adjustment,0xb1b0afbaU-sum);
    }
    return used;
}
