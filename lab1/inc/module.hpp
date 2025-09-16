#ifndef MODULE_HPP
#define MODULE_HPP


#include <gtkmm/box.h>


class module
{
    public: ~module() = default;
    public: virtual Gtk::Box& get_module_box() = 0;
};


#endif // MODULE_HPP
