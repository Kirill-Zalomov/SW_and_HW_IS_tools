#include <gtkmm/treemodel.h>
#include <gtkmm/cellrenderertext.h>
#include <gtkmm/cellrendererpixbuf.h>
#include <iostream>


#include "main_area/file_viewer/file_tree_module.hpp"


file_tree_module::file_tree_module()
    : main_box_ ( Gtk::Orientation::VERTICAL ),
      title_label_ ( "Структура файлов" ),
      scrolled_window_(),
      tree_view_()
{
    tree_model_ = Gtk::TreeStore::create ( columns_ );
    tree_view_.set_model ( tree_model_ );

    configure_box();
}

Gtk::Box& file_tree_module::get_module_box()
{
    return main_box_;
}

void file_tree_module::configure_box()
{
    title_label_.set_halign ( Gtk::Align::START );
    title_label_.set_margin_bottom ( 10 );
    title_label_.set_margin_start ( 5 );

    tree_view_.set_headers_visible ( false );
    tree_view_.set_vexpand ( true );
    tree_view_.set_hexpand ( true );

    auto icon_renderer = Gtk::make_managed<Gtk::CellRendererPixbuf>();
    auto text_renderer = Gtk::make_managed<Gtk::CellRendererText>();

    auto tree_view_column = Gtk::TreeViewColumn();
    tree_view_column.pack_start ( *icon_renderer, false );
    tree_view_column.pack_start ( *text_renderer, true );

    tree_view_column.set_cell_data_func ( *icon_renderer,
                                          [this] ( Gtk::CellRenderer* renderer, const Gtk::TreeModel::const_iterator& iter )
    {
        auto pixbuf_renderer = dynamic_cast<Gtk::CellRendererPixbuf*> ( renderer );
        if ( pixbuf_renderer )
        {
            Glib::ustring icon_name;
            if ( ( *iter ) [columns_.col_is_directory] )
            {
                icon_name = "folder";
            }
            else
            {
                icon_name = "text-x-generic";
            }
            pixbuf_renderer->property_icon_name() = icon_name;
        }
    } );

    tree_view_column.set_cell_data_func ( *text_renderer,
                                          [this] ( Gtk::CellRenderer* renderer, const Gtk::TreeModel::const_iterator& iter )
    {
        auto text_renderer = dynamic_cast<Gtk::CellRendererText*> ( renderer );
        if ( text_renderer )
        {
            text_renderer->property_text() = ( *iter ) [columns_.col_name];
        }
    } );

    tree_view_.append_column ( tree_view_column );

    tree_view_.signal_row_expanded().connect (
        sigc::mem_fun ( *this, &file_tree_module::on_row_expanded ) );

    scrolled_window_.set_child ( tree_view_ );
    scrolled_window_.set_vexpand ( true );
    scrolled_window_.set_hexpand ( true );
    scrolled_window_.set_margin ( 5 );

    main_box_.set_halign ( Gtk::Align::FILL );
    main_box_.set_valign ( Gtk::Align::FILL );
    main_box_.set_hexpand ( true );
    main_box_.set_vexpand ( true );
    main_box_.set_margin ( 10 );
    main_box_.set_spacing ( 10 );

    main_box_.append ( title_label_ );
    main_box_.append ( scrolled_window_ );
}

void file_tree_module::display_directory ( const std::filesystem::path& directory_path )
{
    clear();

    if ( !std::filesystem::exists ( directory_path ) || !std::filesystem::is_directory ( directory_path ) )
    {
        std::cerr << "Директория не существует или не является папкой: " << directory_path << std::endl;
        return;
    }

    auto iter = tree_model_->append();
    auto row = *iter;
    row[columns_.col_name] = directory_path.filename().string();
    row[columns_.col_path] = directory_path.string();
    row[columns_.col_is_directory] = true;
    row[columns_.col_icon] = "folder";

    populate_tree ( directory_path, iter );

    Gtk::TreePath root_path ( iter );
    tree_view_.expand_row ( root_path, false );
}

void file_tree_module::populate_tree ( const std::filesystem::path& path, const Gtk::TreeModel::iterator& parent_iter )
{
    try
    {
        for ( const auto& entry : std::filesystem::directory_iterator ( path ) )
        {
            // Используем итератор родителя для добавления дочерних элементов
            auto iter = tree_model_->append ( parent_iter->children() );
            auto row = *iter;

            row[columns_.col_name] = entry.path().filename().string();
            row[columns_.col_path] = entry.path().string();
            row[columns_.col_is_directory] = entry.is_directory();

            if ( entry.is_directory() )
            {
                row[columns_.col_icon] = "folder";
                // Добавляем пустой child для отображения треугольника
                tree_model_->append ( iter->children() );
            }
            else
            {
                row[columns_.col_icon] = "text-x-generic";
            }
        }
    }
    catch ( const std::filesystem::filesystem_error& e )
    {
        std::cerr << "Ошибка доступа к директории: " << e.what() << std::endl;
    }
}

void file_tree_module::on_row_expanded ( const Gtk::TreeModel::iterator& iter, const Gtk::TreeModel::Path& path )
{
    auto row = *iter;
    if ( row[columns_.col_is_directory] )
    {
        // Получаем путь как строку
        Glib::ustring path_str = row[columns_.col_path];
        std::filesystem::path dir_path ( path_str );

        // Очищаем детей - удаляем все дочерние элементы
        auto children = iter->children();
        auto child_iter = children.begin();
        while ( child_iter != children.end() )
        {
            child_iter = tree_model_->erase ( child_iter );
        }

        // Заполняем реальными данными
        populate_tree ( dir_path, iter );
    }
}

void file_tree_module::clear()
{
    tree_model_->clear();
}
