#pragma once
#include "wort_review.hpp"
#include <cerrno>
#include <cstdio>
#include <string>
#include <unistd.h>
#include <vector>
#ifndef WORT_DIR
#define WORT_DIR "/sdcard/"
#endif
namespace wort {
// Offsets come from LVGL's actual wrapped lines. Keep a section together
// when it fits on a fresh page. Never break inside a UTF-8 character.
inline std::vector<size_t> cardCuts(const std::string& text,const std::vector<size_t>& lines,
                                    size_t rows,bool sections){
    std::vector<size_t> cuts{0};
    if(!rows)rows=1;
    size_t start=0;
    while(start+rows<lines.size()){
        size_t end=start+rows;
        if(sections){
            for(size_t i=end;i>start;--i){
                size_t pos=lines[i];
                if(pos<2||text[pos-1]!='\n'||text[pos-2]!='\n')continue;
                size_t next=i+1;
                while(next<lines.size()&&text[lines[next]]!='\n')++next;
                if(next-i<=rows||i+1==end)end=i;
                break;
            }
            while(end<lines.size()&&text[lines[end]]=='\n')++end;
        }
        if(end>=lines.size())break;
        cuts.push_back(lines[end]);
        start=end;
    }
    return cuts;
}
struct Session {
    Review r;
    int page=0;
    std::string front,answer,error;
    bool ready=false;
    static constexpr auto logpath=WORT_DIR CAT_DECK ".LOG";
    // Lower bound for an empty deck: revision date 2026-12-29 UTC.
    // Never change the device clock. Unpowered time cannot be inferred.
    int64_t anchor=1798502400;
    mutable bool ticking=false;
    mutable int64_t origin=0;
    static bool approximate(int64_t raw){return raw<1704067200;}
    int64_t scheduleTime(int64_t raw) const{
        if(!approximate(raw))return raw;
        if(!ticking){origin=raw;ticking=true;}
        return anchor+(raw>origin?raw-origin:0);
    }
    struct Progress {
        int fresh=0, known=0, missed=0, due=0;
        int seen() const {return known+missed;}
    };
    Progress progress(int64_t now) const{
        now=scheduleTime(now);
        Progress p;
        for(int i=0;i<count;++i)if(r.includes(i,r.cursor)){
            auto rec=r.records[i];
            if(!rec.due){++p.fresh;continue;}
            if(rec.level)++p.known;else ++p.missed;
            if(rec.due<=now)++p.due;
        }
        return p;
    }
    std::string status(int64_t now) const{
        if(!ready||!error.empty()||r.unit<0)return "";
        auto p=progress(now);
        return "剩"+std::to_string(p.fresh+p.due)+"  会"+std::to_string(p.known)+"  不会"+std::to_string(p.missed);
    }
    int last=count;
    int bookmark=-1;
    std::string lastWord;
    static constexpr auto pospath=WORT_DIR CAT_DECK ".POS";
    void remember(){
        if(bookmark==r.cursor)return;
        // Optional cursor only. Review history remains in the original W1 format.
        FILE* f=fopen(pospath,"wb");
        if(!f)return;
        bool ok=fputc('A'+r.cursor,f)!=EOF;
        if(fclose(f)==0&&ok)bookmark=r.cursor;
    }
    bool load(){
        FILE* f=fopen(logpath,"rb");
        if(!f)return errno==ENOENT;
        char buf[100];
        bool ok=true;
        while(fgets(buf,sizeof buf,f)){
            int id,level;long long due;char end;
            if(sscanf(buf,"W1 %d %d %lld%c",&id,&level,&due,&end)!=4 ||
               end!='\n'||id<0||id>=count||level<0||level>6||due<1||due>9999999999LL){
                ok=false;break;
            }
            const auto graded=due-Review::interval(level);
            if(graded>anchor)anchor=graded;
            last=id;
            r.records[id]={due,static_cast<uint8_t>(level)};
        }
        ok=ok&&!ferror(f);fclose(f);return ok;
    }
    bool save(int id,Record rec){
        FILE* f=fopen(logpath,"ab");
        if(!f)return false;
        bool ok=fprintf(f,"W1 %d %d %lld\n",id,int(rec.level),(long long)rec.due)>0 &&
                fflush(f)==0 && fsync(fileno(f))==0;
        return fclose(f)==0&&ok;
    }
    bool read(int i){
        if(i<0||i>=count)return false;
        front=prompts[i];
        answer=answers[i];
        return true;
    }
    void fail(const char* msg){ready=false;error=msg;}
    void begin(){
        ready=load();
        if(!ready)fail("无法读取进度，请检查 TF 卡");
        else if(!read(last<count?last:0))fail("词卡无效");
        else{
            if(last<count){r.cursor=groups[last];lastWord=front;}
            FILE* f=fopen(pospath,"rb");
            if(f){
                int c=fgetc(f)-'A';
                if(c>=0&&c<=Review::all&&fgetc(f)==EOF)bookmark=r.cursor=c;
                fclose(f);
            }
        }
    }
    void update(int64_t now){
        if(!ready||r.unit<0||r.current>=0)return;
        r.select(scheduleTime(now));
        if(r.current>=0&&!read(r.current))fail("词库读取失败，请检查 TF 卡");
    }
    bool key(Key k,int64_t now){
        if(k==Key::Back&&(!ready||r.unit<0))return false;
        if(!ready)return true;
        now=scheduleTime(now);
        error.clear();
        int before=r.current;
        if(r.press(k,now,[this](int id,Record n){
            if(save(id,n)){last=id;lastWord=front;return true;}
            fail("进度写入失败，请检查 TF 卡");return false;
        })){
            if(r.unit>=0&&before<0)remember();
            page=0;
            if(r.current>=0&&r.current!=before&&!read(r.current))fail("词库读取失败，请检查 TF 卡");
        }
        return true;
    }
    std::string body(int64_t now) const{
        if(!error.empty())return error;
        if(r.unit<0){
            auto p=progress(now);
            std::string text=std::string("每日单词\n")+titles[r.cursor]+
                "\n\n已学 "+std::to_string(p.seen())+"/"+std::to_string(p.fresh+p.seen())+
                "   新词 "+std::to_string(p.fresh)+
                "\n会 "+std::to_string(p.known)+"   不会 "+std::to_string(p.missed)+
                "\n到期复习 "+std::to_string(p.due);
            if(last<count&&r.includes(last,r.cursor))
                text+="\n\n上次 "+lastWord+(r.records[last].level?"  会":"  不会");
            if(approximate(now))text+="\n离线估时";
            return text;
        }
        if(r.current<0)return "本轮完成\n按下返回单元";
        if(!r.back)return front;
        std::string text="【单词翻译】\n"+front+"\n"+answer;
        for(const char* title:{"常用搭配","职场例句"}){
            std::string marker=std::string("\n")+title+"\n";
            auto at=text.find(marker);
            if(at!=std::string::npos)
                text.replace(at,marker.size(),std::string("\n\n【")+title+"】\n");
        }
        return text;
    }
};
}
