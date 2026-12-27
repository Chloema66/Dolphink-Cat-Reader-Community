// Included once at the end of the Reader display translation unit.
#include "wort_session.hpp"
#include <ctime>
namespace {
std::unique_ptr<wort::Session> wg_session;
}
#include "application.h"
void CustomEpdDisplay::OpenWort() {
    if (!app_selector_mode_ || selected_app_ != 4 || IsWort()) return;
    wg_session.reset(new wort::Session());
    if(!MountSdCard(false))wg_session->fail("TF 卡未就绪");
    else wg_session->begin();
    DisplayLockGuard lock(this);
    app_selector_mode_ = false;
    lv_obj_add_flag(app_selector_container_, LV_OBJ_FLAG_HIDDEN);
    wg_active_.store(true);
    lv_obj_clear_flag(wg_panel_, LV_OBJ_FLAG_HIDDEN);
    bw_base_pending_ = true;
    RenderWort();
}
void CustomEpdDisplay::WortKey(int key) {
    if (!IsWort() || !wg_session) return;
    auto& s = *wg_session;
    auto now = std::time(nullptr);
    if (key == 1 && s.r.current >= 0 && (s.r.back || s.page + 1 < wg_pages_)) {
        s.page = (s.page + 1) % wg_pages_;
    } else if (!s.key(static_cast<wort::Key>(key), now)) {
        ShowAppSelector();
        wg_session.reset();
        return;
    }
    DisplayLockGuard lock(this);
    if (IsWort()) RenderWort();
}
void CustomEpdDisplay::RenderWort() {
    auto& s = *wg_session;
    const auto now=std::time(nullptr);
    auto text = s.body(now);
    lv_label_set_text(wg_status_,s.status(now).c_str());
    auto font = lv_obj_get_style_text_font(wg_text_, LV_PART_MAIN);
    lv_text_attributes_t attr;
    lv_text_attributes_init(&attr);
    attr.letter_space = lv_obj_get_style_text_letter_space(wg_text_, LV_PART_MAIN);
    attr.text_flags = LV_TEXT_FLAG_NONE;
    attr.max_width = LV_HOR_RES - 48;
    const bool card=s.ready&&s.error.empty()&&s.r.current>=0;
    const bool answer=card&&s.r.back;
    const int width=LV_HOR_RES-48;
    int scale=256;
    if(card&&!answer){
        lv_point_t size{};
        lv_txt_get_size(&size,text.c_str(),font,attr.letter_space,0,width,LV_TEXT_FLAG_NONE);
        if(size.y<=font->line_height&&size.x*9<=width*8)scale=288;
    }
    lv_obj_set_style_text_align(wg_text_,LV_TEXT_ALIGN_LEFT,0);
    lv_obj_set_style_transform_pivot_x(wg_text_,0,0);
    lv_obj_set_style_transform_pivot_y(wg_text_,0,0);
    lv_obj_set_style_transform_scale_x(wg_text_,scale,0);
    lv_obj_set_style_transform_scale_y(wg_text_,scale,0);
    lv_obj_set_width(wg_text_,width*256/scale);
    lv_obj_align(wg_text_,answer?LV_ALIGN_TOP_LEFT:LV_ALIGN_LEFT_MID,24,answer?94:-8);
    attr.max_width=width*256/scale;
    int pitch = font->line_height + lv_obj_get_style_text_line_space(wg_text_, LV_PART_MAIN);
    int rows = (LV_VER_RES - 224)*256 / ((pitch > 0 ? pitch : 40)*scale);
    if (rows < 1) rows = 1;
    std::vector<size_t> lines;
    for (size_t i=0; i<text.size();) {
        lines.push_back(i);
        auto n = lv_text_get_next_line(text.data()+i, text.size()-i, font, nullptr, &attr);
        if (!n) break;
        i+=n;
    }
    auto cuts=wort::cardCuts(text,lines,rows,answer);
    wg_pages_ = int(cuts.size());
    cuts.push_back(text.size());
    if (s.page>=wg_pages_) s.page=0;
    auto part=text.substr(cuts[s.page],cuts[s.page+1]-cuts[s.page]);
    while(!part.empty()&&part.back()=='\n')part.pop_back();
    lv_label_set_text(wg_text_,part.c_str());
    std::string hint = !s.ready ? "BOOT 返回" : s.r.unit<0 ? "上下选单元   按下进入" :
        s.r.current<0 ? "按下返回" : s.r.back ? "上不会  下会" : "按下翻面  下拨记住";
    if (wg_pages_>1) {
        if(card&&!answer)hint=s.page+1<wg_pages_?"按下换页  下拨记住":"按下翻面  下拨记住";
        else hint+="  按下换页";
        hint+=" "+std::to_string(s.page+1)+"/"+std::to_string(wg_pages_);
    }
    lv_label_set_text(wg_hint_,hint.c_str());
}
