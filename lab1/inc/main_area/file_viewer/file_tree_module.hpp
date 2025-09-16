#pragma once


#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gtkmm/treeview.h>
#include <gtkmm/treestore.h>
#include <gtkmm/scrolledwindow.h>
#include <filesystem>


#include "module.hpp"


class file_tree_module : public module
{
    // Столбцы TreeView
    class ModelColumns : public Gtk::TreeModel::ColumnRecord
    {
        public: ModelColumns()
        {
            add(col_name);
            add(col_path);
            add(col_is_directory);
            add(col_icon);
        }

        Gtk::TreeModelColumn<Glib::ustring> col_name;
        Gtk::TreeModelColumn<Glib::ustring> col_path;
        Gtk::TreeModelColumn<bool> col_is_directory;
        Gtk::TreeModelColumn<Glib::ustring> col_icon;
    };


    private: Gtk::Box main_box_;
    private: Gtk::Label title_label_;
    private: Gtk::ScrolledWindow scrolled_window_;
    private: Gtk::TreeView tree_view_;
    private: Glib::RefPtr<Gtk::TreeStore> tree_model_;
    private: ModelColumns columns_;


    public: file_tree_module();
    public: ~file_tree_module() override = default;

    public: Gtk::Box& get_module_box() override;

    public: void display_directory(const std::filesystem::path& directory_path);
    public: void clear();


    private: void configure_box() override;
    private: void populate_tree(const std::filesystem::path& path, const Gtk::TreeModel::Row& parent_row);
    private: void on_row_expanded(const Gtk::TreeModel::iterator& iter, const Gtk::TreeModel::Path& path);
};
