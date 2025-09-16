#include "main_area/password_input_module/password_input_module.hpp"


password_input_module::password_input_module()
{
    inviting_label_ = Gtk::Label("Ключ шифрования:");
    inviting_label_.set_margin_start(8);

    password_textfield_.set_show_peek_icon(true);
    password_textfield_.set_margin_start(8);
    password_textfield_.set_size_request(200, 30);

    configure_box();
}


void password_input_module::configure_box()
{
    password_input_module_box_.set_halign(Gtk::Align::FILL);
    password_input_module_box_.set_orientation(Gtk::Orientation::HORIZONTAL);
    password_input_module_box_.set_size_request(-1, 40);
    password_input_module_box_.set_spacing(8);
    password_input_module_box_.set_margin_top(8);

    password_input_module_box_.append(inviting_label_);
    password_input_module_box_.append(password_textfield_);
}


void password_input_module::set_password_visibility(bool is_visible)
{
    password_textfield_.set_visible(is_visible);
}


bool password_input_module::get_password_visibility()
{
    return password_textfield_.get_visible();
}


Glib::ustring password_input_module::get_password()
{
    return password_textfield_.get_text();
}


Gtk::Box& password_input_module::get_module_box()
{
    return password_input_module_box_;
}
