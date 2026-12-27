#include "wort_session.hpp"
#include <cassert>
using namespace wort;
int main(){
    Session s;s.begin();assert(s.ready);
    const int64_t t=1800000000;
    s.key(Key::Up,t);assert(s.r.cursor==Review::all);
    s.key(Key::Confirm,t);
    for(int i=0;i<count;++i){
        assert(s.r.current==i&&s.body(t)==prompts[i]);
        if(i%2==0){
            s.key(Key::Confirm,t);
            assert(s.body(t).find("【职场例句】")!=std::string::npos);
            s.key(Key::Up,t);
        }else s.key(Key::Down,t);
    }
    Session next; next.begin();assert(next.ready&&next.r.cursor==Review::all);
    assert(next.progress(t).known==count/2&&next.progress(t).seen()==count);
    assert(next.progress(t+599).due==0);
    next.key(Key::Confirm,t+600);assert(next.r.current==0);
}
