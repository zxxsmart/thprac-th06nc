#include "module.h"
#include "thprac_locale_def.h"
#include "ecl_map.h"
#include <vector>
#include <cstring>
#include <utility>
#include <stdexcept>

namespace THPrac::TH06NC {
using namespace TH06;
using std::pair;
namespace {
int warpedFrame{};
int failureOffset{};
bool needsBossAssets{};
int TranslateFrame(int oldTime) {
    for(auto& map:frameMap)if(map.stage==thPracParam.stage+1 && map.oldTime>=oldTime)
        return map.newTime+(oldTime-map.oldTime);
    throw std::runtime_error("Missing timeline anchor");
}
class ECLHelper {
    struct Write { int oldOffset; std::vector<unsigned char> bytes; };
    std::vector<Write> writes;
    struct NativeWrite { int offset,opcode,part; bool timeline; std::vector<unsigned char> bytes; };
    std::vector<NativeWrite> nativeWrites;
    int position{};
public:
    template<class T> void Native(int offset,int opcode,int part,bool timeline,T value) {
        static_assert(std::is_integral_v<T>);
        auto data=reinterpret_cast<unsigned char*>(&value);
        nativeWrites.push_back({offset,opcode,part,timeline,{data,data+sizeof(T)}});
    }
    void SetPos(int p) { position=p; }
    template<class T> ECLHelper& operator<<(T value) {
        static_assert(std::is_integral_v<T>);
        auto p=reinterpret_cast<unsigned char*>(&value);
        writes.push_back({position,{p,p+sizeof(T)}});
        position+=sizeof(T);return *this;
    }
    template<class T> ECLHelper& operator<<(pair<int,T> value) {
        SetPos(value.first);return *this<<value.second;
    }
    bool Apply() {
        auto script=*reinterpret_cast<unsigned char**>(imageBase+Simulation().EclFile);
        if(!script)return false;
        int stage=thPracParam.stage+1;
        struct Translated { unsigned char* dest; std::vector<unsigned char> bytes; };
        std::vector<Translated> pending,nativePending;
        for(auto& write:nativeWrites){
            auto size=scriptGuards[stage-1].size;
            if(write.offset<0 || size_t(write.offset)+12>size || write.part<0)return false;
            uint16_t opcode,length;memcpy(&opcode,script+write.offset+4,2);memcpy(&length,script+write.offset+6,2);
            if(opcode!=write.opcode || length<(write.timeline?8:12) || size_t(write.offset)+length>size ||
               size_t(write.part)+write.bytes.size()>length)return false;
            nativePending.push_back({script+write.offset+write.part,write.bytes});
        }
        for(auto& write:writes) {
            // NC moved this damage-enable instruction out of the final-card
            // prelude into its setup sub. There is no prelude timestamp to edit.
            if(stage==7 && write.oldOffset==0xbe90 && write.bytes.size()==4)continue;
            const EclMap* found=nullptr;
            for(auto& map:eclMap) if(map.stage==stage && write.oldOffset>=map.oldOffset &&
                write.oldOffset+int(write.bytes.size())<=map.oldOffset+map.oldSize) {found=&map;break;}
            if(!found || write.oldOffset-found->oldOffset+int(write.bytes.size())>found->newSize){failureOffset=write.oldOffset;return false;}
            pending.push_back({script+found->newOffset+(write.oldOffset-found->oldOffset),write.bytes});
            if(found->timeline && write.oldOffset==found->oldOffset && write.bytes.size()==2){
                int16_t oldTime;memcpy(&oldTime,write.bytes.data(),2);
                // Zero means skip this event, not a frame before the new stage.
                int16_t newTime=oldTime==0?0:int16_t(TranslateFrame(oldTime));
                memcpy(pending.back().bytes.data(),&newTime,2);
            }
            if(!found->timeline && write.oldOffset==found->oldOffset && write.bytes.size()==4)
                for(auto& extra:extraTimeMap)if(extra.stage==stage && extra.oldFollowing==write.oldOffset){
                    int before,after;memcpy(&before,script+extra.newOffset,4);memcpy(&after,write.bytes.data(),4);
                    if(after<before)pending.push_back({script+extra.newOffset,write.bytes});
                }
        }
        // Translate call operands after all recipe writes have supplied their new opcode.
        for(auto& map:eclMap) if(map.stage==stage && !map.timeline && map.oldSize>=12) {
            auto instruction=script+map.newOffset;
            uint16_t opcode;memcpy(&opcode,instruction+4,2);
            for(auto& p:pending) if(p.dest<=instruction+4 && p.dest+p.bytes.size()>=instruction+6)
                memcpy(&opcode,p.bytes.data()+(instruction+4-p.dest),2);
            bool subRef=opcode==35||(opcode>=37&&opcode<=42)||opcode==95||opcode==108||opcode==109||opcode==114||opcode==116;
            if(subRef)for(auto& p:pending)if(p.dest==instruction+12&&p.bytes.size()==4) {
                int sub;memcpy(&sub,p.bytes.data(),4);bool translated=sub<0;
                for(auto& entry:subMap)if(entry.stage==stage&&entry.oldSub==sub){sub=entry.newSub;translated=true;break;}
                if(!translated){failureOffset=map.oldOffset+12;return false;}
                memcpy(p.bytes.data(),&sub,4);
            }
        }
        pending.insert(pending.end(),nativePending.begin(),nativePending.end());
        for(auto& p:pending)memcpy(p.dest,p.bytes.data(),p.bytes.size());
        return true;
    }
};
void ECLWarp(int32_t oldTime) {
    warpedFrame=TranslateFrame(oldTime);
}
void ECLSetHealth(ECLHelper& ecl,int offset,int32_t time,int32_t hp) {
    ecl.SetPos(offset);ecl<<time<<0x0010006f<<0x00ffff00<<hp;
}
void ECLSetTime(ECLHelper& ecl,int offset,int32_t time,int32_t timer) {
    ecl.SetPos(offset);ecl<<time<<0x00100073<<0x00ffff00<<timer;
}
void ECLStall(ECLHelper& ecl,int offset) {
    ecl.SetPos(offset);ecl<<0x99999<<0x000c0000<<0x0000ff00;
}
// These assets are normally loaded by dialogue; custom practice skips it.
void ECLNameFix() { needsBossAssets=true; }
#include "practice_patches.inl"
#include "stage_warp.inl"
}
bool ApplyEcl() {
    failureOffset=0;
    needsBossAssets=false;
    warpedFrame=thPracParam.frame;
    ECLHelper ecl;
    try {
        if(thPracParam.stage<0||thPracParam.stage>6)return false;
        auto script=*reinterpret_cast<const unsigned char**>(imageBase+Simulation().EclFile);
        auto guard=scriptGuards[thPracParam.stage];
        if(!script)return false;
        MEMORY_BASIC_INFORMATION memory{};
        if(!VirtualQuery(script,&memory,sizeof(memory))||memory.State!=MEM_COMMIT||
           script+guard.size>static_cast<unsigned char*>(memory.BaseAddress)+memory.RegionSize)return false;
        uint64_t hash=14695981039346656037ULL;
        for(size_t i=0;i<guard.size;++i)hash=(hash^script[i])*1099511628211ULL;
        // The current simulation changed one operand at offset 0x6794 in stage 5.
        const bool updatedStage5 = Rva::sessionDescriptor && !Rva::UsesReplaySimulation10F(imageBase)
            && thPracParam.stage == 4 && hash == 0x939af970a7cef10bULL;
        if(hash!=guard.digest && !updatedStage5)return false;
        if(thPracParam.section>=10000) {
            int portion=thPracParam.section%100;
            if(portion<1||portion>PortionCounts[thPracParam.stage]||thPracParam.section/100!=101+thPracParam.stage)return false;
            THStageWarp(ecl,thPracParam.stage+1,portion);
        } else if(IsAddedSpell(thPracParam.section)){
            if(thPracParam.stage!=6)return false;
            ECLNameFix();
            // Use the extra boss's own timeline, beyond the original final
            // card and its unlock/dialogue branch. Preserve all later phases.
            warpedFrame=8500;
            constexpr int entries[]={101,106,112};
            ecl.Native(0x12f24,0,2,true,int16_t(37)); // Spawn the normal Flandre base.
            ecl.Native(0x3436,109,12,false,entries[thPracParam.section-FragileWing]);
        } else if(thPracParam.section)THPatch(ecl,static_cast<th_sections_t>(thPracParam.section));
        if(!ecl.Apply())return false;
        *reinterpret_cast<int*>(imageBase+Simulation().TimelineFrame)=warpedFrame;
        return true;
    } catch(...) {return false;}
}
int EclFailureOffset() { return failureOffset; }
bool EclNeedsBossAssets() { return needsBossAssets; }
int NativeTimelineFrame(int stage,int oldTime) {
    for(auto& map:frameMap)if(map.stage==stage && map.oldTime>=oldTime)return map.newTime+(oldTime-map.oldTime);
    return oldTime;
}
}
