#include "status_bar/status_bar_module.hpp"


status_bar_module::status_bar_module(const Glib::ustring& initial_content)
{
    status_bar_label_ = Gtk::Label("Статус: ");
    status_bar_content_ = Gtk::Label(initial_content);

    configure_box();
}


void status_bar_module::configure_box()
{
    status_bar_box_.set_halign(Gtk::Align::FILL);
    status_bar_box_.set_orientation(Gtk::Orientation::HORIZONTAL);
    status_bar_box_.set_size_request(-1, 40);

    status_bar_box_.append(status_bar_label_);
    status_bar_box_.append(status_bar_content_);
}


void status_bar_module::set_content(const Glib::ustring& new_content)
{
    status_bar_content_.set_label(new_content);
}


Gtk::Box& status_bar_module::get_module_box()
{
    return status_bar_box_;
}
