#ifndef PASSWORD_INPUT_MODULE
#define PASSWORD_INPUT_MODULE


#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gtkmm/passwordentry.h>


#include "password_input.hpp"
#include "../../module.hpp"


class password_input_module : public password_input, public module
{
    private: Gtk::Box password_input_module_box_;
    private: Gtk::Label inviting_label_;
    private: Gtk::PasswordEntry password_textfield_;


    public: password_input_module();

    public: void set_password_visibility(bool is_visible) override;
    public: bool get_password_visibility() override;
    public: Glib::ustring get_password() override;
    public: Gtk::Box& get_module_box() override;

    private: void configure_box() override;
};


#endif // PASSWORD_INPUT_MODULE
