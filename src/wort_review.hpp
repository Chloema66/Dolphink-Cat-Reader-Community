#pragma once
#include <stdint.h>
#include "wort_index.hpp"

namespace wort {
constexpr int count = sizeof(groups)/sizeof(groups[0]);
struct Record { int64_t due = 0; uint8_t level = 0; };
enum class Key { Up, Confirm, Down, Back };
struct Review {
  static constexpr int all=sizeof(titles)/sizeof(titles[0])-1;
  int unit=-1, cursor=0;
  bool includes(int i,int u) const { return u==all || groups[i]==u; }
  Record records[count]{};
  int current = -1;
  bool back = false;

  static int64_t interval(int level){
    static constexpr int days[]={1,3,7,14,30,60};
    return level ? days[level-1]*86400LL : 600;
  }
  // Scheduling time may be approximate after offline cold boot.
  void select(int64_t now) {
    if (unit<0 || current >= 0) return;
    int fresh = -1;
    for (int i=0;i<count;++i) {
      if (!includes(i,unit)) continue;
      auto due = records[i].due;
      if (!due) { if (fresh<0) fresh=i; continue; }
      if (due<=now && (current<0 || due<records[current].due)) current=i;
    }
    if (current<0) current=fresh;
  }

  // Pass one event per release. Draw deck[current][0] only until back.
  template<class Save>
  bool press(Key key, int64_t now, Save save) {
    if (key==Key::Back || (unit>=0 && current<0 && key==Key::Confirm)) {
      current=unit=-1; back=false; return true;
    }
    if (unit<0) {
      if(key==Key::Confirm){unit=cursor;select(now);}
      else cursor=(cursor+(key==Key::Up?all:1))%(all+1);
      return true;
    }
    if (current<0) return false;
    if (key==Key::Confirm) { back=true; return true; }
    // Down grades a familiar card on either side. Only the back accepts Up.
    if (key!=Key::Down && !(back && key==Key::Up)) return false;
    Record next;
    if (key==Key::Down) {
      auto old=records[current].level;
      next.level=old<6?old+1:6;
    }
    next.due=now+interval(next.level);
    if (!save(current,next)) return false;
    records[current]=next;
    current=-1;
    back=false;
    select(now);
    return true;
  }
};
}
