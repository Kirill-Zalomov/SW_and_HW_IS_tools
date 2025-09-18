#include "main_area/file_viewer_module/file_viewer_module.hpp"


file_viewer_module::file_viewer_module()
{
    scrolled_window_.set_child(tree_view_);
    scrolled_window_.set_policy(Gtk::PolicyType::AUTOMATIC, Gtk::PolicyType::AUTOMATIC);
    scrolled_window_.set_expand();

    current_destination_.set_text("<Текущий путь>");
    current_destination_.set_margin_start(8);

    file_viewer_module_box_.append(scrolled_window_);
    file_viewer_module_box_.append(scrolled_window_);

    // Создаем модель
    tree_model_ = Gtk::ListStore::create(columns_);

    // Создаем сортированную модель для размещения папок вверху
    auto sort_model = Gtk::TreeModelSort::create(tree_model_);
    sort_model->set_sort_column(columns_.is_folder_, Gtk::SortType::DESCENDING);
    tree_view_.set_model(sort_model);

    // Заполняем данными
    populate_treeview();

    // Колонка c картинкой папки
    auto cell_renderer_icon = Gtk::make_managed<Gtk::CellRendererPixbuf>();
    auto column_icon = Gtk::make_managed<Gtk::TreeViewColumn>("", *cell_renderer_icon);
    column_icon->add_attribute(cell_renderer_icon.property_paintable(), columns_.icon_);
    column_icon->set_resizable(false);
    column_icon->set_fixed_width(30); // Фиксированная ширина для иконки
    column_icon->set_expand(false);
    tree_view_.append_column(*column_icon);

    // Колонка "Имя" - растягивается под размер окна
    auto column_name = Gtk::make_managed<Gtk::TreeViewColumn>("Имя", columns_.name_);
    column_name->set_resizable(true);
    column_name->set_expand(true);
    tree_view_.append_column(*column_name);

    // Колонка "Тип" - фиксированного размера
    auto column_type = Gtk::make_managed<Gtk::TreeViewColumn>("Тип", columns_.type_);
    column_type->set_resizable(false);
    column_type->set_fixed_width(100);
    column_type->set_expand(false);
    tree_view_.append_column(*column_type);

    // Колонка "Размер" - фиксированного размера
    auto column_size = Gtk::make_managed<Gtk::TreeViewColumn>("Размер", columns_.size_);
    column_size->set_resizable(false);
    column_size->set_fixed_width(100);
    column_size->set_expand(false);
    tree_view_.append_column(*column_size);

    // Колонка "Зашифрован" - фиксированного размера с чекбоксом
    auto column_encrypted = Gtk::make_managed<Gtk::TreeViewColumn>("Зашифрован", cell_renderer_encrypted_);
    column_encrypted->add_attribute(cell_renderer_encrypted_, "active", columns_.is_encrypted_);
    column_encrypted->set_resizable(false);
    column_encrypted->set_fixed_width(120);
    column_encrypted->set_expand(false);
    tree_view_.append_column(*column_encrypted);

    // Колонка "Зашифрован" - фиксированного размера с чекбоксом
    auto column_selected = Gtk::make_managed<Gtk::TreeViewColumn>("Выделен", cell_renderer_selected_);
    column_selected->add_attribute(cell_renderer_selected_, "active", columns_.is_selected_);
    column_selected->set_resizable(false);
    column_selected->set_fixed_width(100);
    column_selected->set_expand(false);
    tree_view_.append_column(*column_selected);

    // Делаем колонки с чекбоксами редактируемыми
    cell_renderer_encrypted_.property_activatable() = true;
    cell_renderer_encrypted_.signal_toggled().connect(
        sigc::mem_fun(*this, &file_viewer_module::on_encrypted_toggled)
    );

    cell_renderer_selected_.property_activatable() = true;
    cell_renderer_selected_.signal_toggled().connect(
        sigc::mem_fun(*this, &file_viewer_module::on_selected_toggled)
    );


    // Изменение цвета выделения строки в таблице
    auto style_context = tree_view_.get_style_context();
    auto css_provider = Gtk::CssProvider::create();

    const char* css_style = R"(
        treeview.view:selected {
            background-color: #454545;
            color: white;
        }

        treeview.view:selected:focus {
            background-color: #353535;
        }

        treeview.view:hover {
            background-color: #555555;
        }
    )";


    css_provider->load_from_data(css_style);
    style_context->add_provider(css_provider, GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
}


void file_viewer_module::configure_box()
{
    file_viewer_module_box_.set_orientation(Gtk::Orientation::VERTICAL);
    file_viewer_module_box_.set_halign(Gtk::Align::FILL);
    file_viewer_module_box_.set_valign(Gtk::Align::START);
    file_viewer_module_box_.set_hexpand(true);
    file_viewer_module_box_.set_vexpand(true);
    file_viewer_module_box_.set_margin(5);

    file_viewer_module_box_.append(current_destination_);
    file_viewer_module_box_.append(scrolled_window_);
}


void file_viewer_module::add_record(
    const Glib::ustring& name,
    const Glib::ustring& type,
    const Glib::ustring& size,
    bool is_encrypted,
    bool is_selected,
    bool is_folder
)
{
    auto row = *(tree_model_->append());
    row[columns_.name_] = name;
    row[columns_.type_] = type;
    row[columns_.size_] = size;
    row[columns_.is_encrypted_] = is_encrypted;
    row[columns_.is_selected_] = is_selected;
    row[columns_.is_folder_] = is_folder;
}


void file_viewer_module::clear()
{
    tree_model_->clear();
}


void file_viewer_module::set_current_destination(const Glib::ustring& directory)
{
    current_destination_.set_text(directory);
}


Gtk::Box& file_viewer_module::get_module_box()
{
    return file_viewer_module_box_;
}


// TODO: Удалить метод, когда класс будет готов к эксплуатации
void file_viewer_module::populate_treeview()
{
    tree_model_->clear();

    auto row = *(tree_model_->append());
    row[columns_.name_] = "Documents";
    row[columns_.type_] = "Папка";
    row[columns_.size_] = "-";
    row[columns_.is_encrypted_] = false;
    row[columns_.is_selected_] = false;
    row[columns_.is_folder_] = true;

    row = *(tree_model_->append());
    row[columns_.name_] = "Pictures";
    row[columns_.type_] = "Папка";
    row[columns_.size_] = "-";
    row[columns_.is_encrypted_] = true;
    row[columns_.is_selected_] = false;
    row[columns_.is_folder_] = true;

    row = *(tree_model_->append());
    row[columns_.name_] = "report.pdf";
    row[columns_.type_] = "Файл";
    row[columns_.size_] = "2.5 MB";
    row[columns_.is_encrypted_] = false;
    row[columns_.is_selected_] = false;
    row[columns_.is_folder_] = false;
}


void file_viewer_module::on_encrypted_toggled(const Glib::ustring& path_string)
{
    // Получаем сортированную модель
    auto sort_model = std::dynamic_pointer_cast<Gtk::TreeModelSort>(tree_view_.get_model());
    if (!sort_model) return;

    // Получаем итератор в отсортированной модели
    auto sorted_iter = sort_model->get_iter(path_string);
    if (!sorted_iter) return;

    // Конвертируем в итератор исходной модели
    auto iter = sort_model->convert_iter_to_child_iter(sorted_iter);

    if (iter)
    {
        auto row = *iter;
        bool current_value = row[columns_.is_encrypted_];
        row[columns_.is_encrypted_] = !current_value;
    }
}


void file_viewer_module::on_selected_toggled(const Glib::ustring& path_string)
{
    // Получаем сортированную модель
    auto sort_model = std::dynamic_pointer_cast<Gtk::TreeModelSort>(tree_view_.get_model());
    if (!sort_model) return;

    // Получаем итератор в отсортированной модели
    auto sorted_iter = sort_model->get_iter(path_string);
    if (!sorted_iter) return;

    // Конвертируем в итератор исходной модели
    auto iter = sort_model->convert_iter_to_child_iter(sorted_iter);

    if (iter)
    {
        auto row = *iter;
        bool current_value = row[columns_.is_selected_];
        row[columns_.is_selected_] = !current_value;
    }
}
