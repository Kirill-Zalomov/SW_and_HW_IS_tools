#pragma once


#include <gtkmm/cssprovider.h>
#include <glibmm/ustring.h>
#include <gtkmm/scrolledwindow.h>
#include <gtkmm/treeview.h>
#include <gtkmm/liststore.h>
#include <gtkmm/label.h>
#include <gtkmm/treemodelsort.h>
#include <glibmm/refptr.h>


#include "file_viewer.hpp"
#include "../../module.hpp"


class file_viewer_module : public file_viewer, public module
{
    class column_model : public Gtk::TreeModel::ColumnRecord
    {
        public: column_model()
        {
            add(icon_);
            add(name_);
            add(type_);
            add(size_);
            add(is_encrypted_);
            add(is_selected_);
            add(is_folder_);
        }

        Gtk::TreeModelColumn<Glib::RefPtr<Gdk::Paintable>> icon_;
        Gtk::TreeModelColumn<Glib::ustring> name_;
        Gtk::TreeModelColumn<Glib::ustring> type_;
        Gtk::TreeModelColumn<Glib::ustring> size_;
        Gtk::TreeModelColumn<bool> is_encrypted_;
        Gtk::TreeModelColumn<bool> is_selected_;
        Gtk::TreeModelColumn<bool> is_folder_;
    };



    private: column_model columns_;

    private: Gtk::Box file_viewer_module_box_;
    private: Gtk::Label current_destination_;
    private: Gtk::ScrolledWindow scrolled_window_;
    private: Gtk::TreeView tree_view_;
    private: Glib::RefPtr<Gtk::ListStore> tree_model_;

    private: Gtk::CellRendererToggle cell_renderer_encrypted_;
    private: Gtk::CellRendererToggle cell_renderer_selected_;



    public:  file_viewer_module();
    private: void configure_box() override;
    public:  void add_record(
        const Glib::ustring& name,
        const Glib::ustring& type,
        const Glib::ustring& size,
        bool is_encrypted,
        bool is_selected,
        bool is_folder
    ) override;
    public:  void clear() override;
    public:  void set_current_destination(const Glib::ustring& directory) override;
    public:  Gtk::Box& get_module_box() override;


    private: void populate_treeview();



    protected: void on_encrypted_toggled(const Glib::ustring& path_string);
    protected: void on_selected_toggled(const Glib::ustring& path_string);
};
