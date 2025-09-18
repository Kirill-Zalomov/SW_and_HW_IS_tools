#include "main_area/control_module/control_module.hpp"

control_module::control_module()
{
    inviting_label_ = Gtk::Label("Доступные действия");
    button_encrypt_file_ = Gtk::Button("Зашифровать файл");
    button_decrypt_file_ = Gtk::Button("Расшифровать файл");
    button_encrypt_all_files_ = Gtk::Button("Зашифровать все файлы");
    button_decrypt_all_files_ = Gtk::Button("Расшифровать все файлы");

    configure_box();
}


Gtk::Box& control_module::get_module_box()
{
    return control_module_box_;
}


void control_module::configure_box()
{
    inviting_label_.set_halign(Gtk::Align::START);
    inviting_label_.set_valign(Gtk::Align::START);
    inviting_label_.set_hexpand(true);
    inviting_label_.set_vexpand(false);
    inviting_label_.set_margin_bottom(5);

    box_for_buttons_.set_halign(Gtk::Align::FILL);
    box_for_buttons_.set_hexpand(true);
    box_for_buttons_.set_vexpand(false);
    box_for_buttons_.set_orientation(Gtk::Orientation::HORIZONTAL);

    box_for_buttons_.append(button_encrypt_file_);
    box_for_buttons_.append(button_decrypt_file_);
    box_for_buttons_.append(button_encrypt_all_files_);
    box_for_buttons_.append(button_decrypt_all_files_);
    box_for_buttons_.set_spacing(8);

    control_module_box_.set_halign(Gtk::Align::FILL);
    control_module_box_.set_valign(Gtk::Align::FILL);
    box_for_buttons_.set_hexpand(true);
    box_for_buttons_.set_vexpand(false);
    control_module_box_.set_orientation(Gtk::Orientation::VERTICAL);
    control_module_box_.set_spacing(8);
    control_module_box_.set_margin(8);

    control_module_box_.append(inviting_label_);
    control_module_box_.append(box_for_buttons_);
}
