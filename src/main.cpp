#include "elements/element/align.hpp"
#include "elements/element/button.hpp"
#include "elements/element/element.hpp"
#include "elements/element/label.hpp"
#include "elements/element/style/button.hpp"
#include "elements/element/style/misc.hpp"
#include "elements/support/icon_ids.hpp"
#include "elements/support/theme.hpp"
#include <elements.hpp>


using namespace cycfi::elements;
using namespace cycfi::artist;
namespace el = cycfi::elements;

auto constexpr bkd_color = rgba(255, 255, 255, 255);
auto background = box(bkd_color);
font_descr font_obj{"Manrope"};

auto make_about_page() {
   auto source = momentary_button(
      button_styler{"Open Source"}
         .body_color(rgba(232, 232, 237, 255))
         .text_color(rgba(29, 29, 31, 255))
         .corner_radius(12)
         .margin({20, 14, 20, 14})
   );
   auto website = momentary_button(
      button_styler{"Website"}
         .body_color(rgba(0, 99, 200, 255))
         .text_color(rgba(255, 255, 255, 255))
         .icon(icons::globe)
         .icon_left()
         // .icon_color(rgba(255, 255, 255, 255)) ---- Waiting for fix so it won't bug https://github.com/cycfi/elements/pull/467
         .corner_radius(12)
         .margin({20, 14, 20, 14})
   );

   auto version_pill = momentary_button(
      button_styler{"Version 0.1"} // TODO: Make it actually use the real version num from config
         .body_color(rgba(230, 239, 250, 200))
         .text_color(rgba(0, 88, 179, 255))
         .corner_radius(14)
   );

   source.on_click = [](bool) {};
   website.on_click = [](bool) {};

   return align_center_middle(
      vtile(
         align_center(fixed_size({120, 120}, el::image{"tondeo-icon.png", el::image::fit})), // make sure png is at least 240x240px to stay sharp
         vspace(20),
         align_center(
            heading("tondeo")
               .font(font_obj.black())
               .font_size(36)
               .font_color(rgba(29, 29, 31, 255))
         ),
         vspace(8),
         align_center(
            label("The most optimised screenshot tool ever")
               .font(font_obj.medium())
               .font_size(18)
               .font_color(rgba(91, 96, 106, 255))
         ),
         vspace(14),
         align_center(hsize(50, version_pill)),
         vspace(40),
         align_center(htile_spaced(15, hsize(200, source), hsize(200, website)))
      )
   );
}

int main(int argc, char* argv[]) {
   auto t = get_theme();
   t.element_background_opacity = 0;
   t.label_font = font_descr{"Manrope", 14}.bold();
   set_theme(t);

   app _app("Tondeo");
   window _win(_app.name());
   init_resources();
   _win.on_close = [&_app]() { _app.stop(); };

   view view_(_win);
   view_.content(
        make_about_page(),
        background
   );

   _app.run();
   return 0;
}
