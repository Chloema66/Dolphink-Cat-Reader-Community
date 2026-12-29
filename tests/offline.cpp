#include "wort_session.hpp"
#include <cassert>
using namespace wort;
int main(){
    Session s;s.begin();assert(s.ready);
    assert(s.body(0).find("离线估时")!=std::string::npos);
    s.key(Key::Down,0);s.key(Key::Confirm,0);
    assert(s.r.unit==1&&s.r.current>=0);
    s.key(Key::Confirm,1);assert(s.r.back);
    s.key(Key::Up,2);assert(s.progress(2).missed==1);
    s.key(Key::Down,3);assert(s.progress(3).known==1);
    Session b;b.begin();assert(b.ready&&b.r.cursor==1);
    assert(b.progress(0).seen()==2&&b.progress(598).due==0&&b.progress(599).due==1);
    b.key(Key::Confirm,599);assert(b.r.current>=0&&b.error.empty());
    constexpr int64_t t=1800000000;
    b.key(Key::Down,t);assert(b.r.records[b.last].due==t+86400);
    Session c;c.begin();assert(c.ready&&c.scheduleTime(1)==t);
    assert(c.progress(1).known==2&&c.scheduleTime(t+123)==t+123);
    puts("offline cold boot, resume and clock sync passed");
}
