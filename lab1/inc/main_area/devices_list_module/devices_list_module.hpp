#pragma once



#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gtkmm/button.h>
#include <gtkmm/image.h>
#include <gtkmm/separator.h>
#include <vector>
#include <memory>


#include "devices_list.hpp"
#include "module.hpp"
#include "device.hpp"


class devices_list_module : public devices_list, public module
{
    private: Gtk::Box main_box_;
    private: Gtk::Label title_label_;
    private: Gtk::Box devices_list_module_box_;
    private: Gtk::Separator right_side_separator_;
    private: std::vector<device> devices_;
    private: std::vector<Gtk::Button> device_buttons_;


    public: devices_list_module();
    public: ~devices_list_module() override = default;
    public: void add_device(const device& device) override;
    public: void delete_device(const Glib::ustring& uuid) override;
    public: Gtk::Box& get_module_box() override;
    private: void configure_box() override;


    // TODO: Дописать сигналы
    protected: void on_device_clicked(const device& device);
};
