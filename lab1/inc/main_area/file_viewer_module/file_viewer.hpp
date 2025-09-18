#pragma once


#include <glibmm/ustring.h>


// TODO: Дописать сигнатуры после определения класса записи таблицы
class file_viewer
{
    public: virtual ~file_viewer() = default;

    public: virtual void add_record(
        const Glib::ustring& name,
        const Glib::ustring& type,
        const Glib::ustring& size,
        bool is_encrypted,
        bool is_selected,
        bool is_folder
    ) = 0;

    public: virtual void clear() = 0;
    public: virtual void set_current_destination(const Glib::ustring& directory) = 0;
};
