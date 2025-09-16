#ifndef CONTROL_MODULE_HPP
#define CONTROL_MODULE_HPP


#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/label.h>


#include "../../module.hpp"


class control_module : public module
{
    private: Gtk::Box control_module_box_;
    private: Gtk::Box box_for_buttons_;
    private: Gtk::Label inviting_label_;
    private: Gtk::Button button_encrypt_file_;
    private: Gtk::Button button_decrypt_file_;
    private: Gtk::Button button_encrypt_all_files_;
    private: Gtk::Button button_decrypt_all_files_;

    public: control_module();

    public:  Gtk::Box& get_module_box() override;
    private: void configure_box() override;
};


#endif // CONTROL_MODULE_HPP
