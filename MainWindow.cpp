#define WIN32_LEAN_AND_MEAN
#include "MainWindow.hpp"
#include <windows.h>


MainWindow::MainWindow()
{
    try {
        m_builder = Gtk::Builder::create_from_file("window.ui");
    }
    catch(const Glib::FileError& ex) {
        std::cerr << "FileError: " << ex.what() << std::endl;
        m_main_window = nullptr; 
        return;
    }

    m_main_window = m_builder->get_widget<Gtk::Window>("main_window");
    m_combo_ports = m_builder->get_widget<Gtk::ComboBoxText>("combo_ports");
    m_button_connect = m_builder->get_widget<Gtk::Button>("button_connect");
    m_button_scan_ports = m_builder->get_widget<Gtk::Button>("button_scan_ports");
    m_log_view = m_builder->get_widget<Gtk::TextView>("log_view");
    m_entry_command = m_builder->get_widget<Gtk::Entry>("entry_command");
    m_statusbar = m_builder->get_widget<Gtk::Statusbar>("statusbar");

    if(!m_main_window || !m_combo_ports || !m_button_connect || !m_log_view || !m_entry_command || !m_statusbar || !m_button_scan_ports) {
        throw std::runtime_error("UI dosyasindaki bir veya daha fazla widget'a erisilemedi.");
    }

    scan_for_ports();

    m_button_connect->signal_clicked().connect(sigc::mem_fun(*this, &MainWindow::on_connect_button_clicked));
    m_button_scan_ports->signal_clicked().connect(sigc::mem_fun(*this, &MainWindow::on_scan_ports_button_clicked)); 
    m_entry_command->signal_activate().connect(sigc::mem_fun(*this, &MainWindow::on_command_entry_activated));

    m_statusbar->push("Kontrolcü ve arayüz basariyla olusturuldu.");

}

MainWindow::~MainWindow() {}

Gtk::Window* MainWindow::get_window() {
    return m_main_window;
}

void MainWindow::on_connect_button_clicked() {
    if (m_is_connected) { 
        m_serial_port.close();
        m_is_connected = false;
        m_button_connect->set_label("Bağlan");
        m_statusbar->push("Bağlantı kesildi.");
        m_combo_ports->set_sensitive(true); 
    } else { 
        std::string selected_port = m_combo_ports->get_active_text();
        if (selected_port.empty()) {
            m_statusbar->push("Hata: Lütfen bir port seçin.");
            return;
        }

        if (m_serial_port.open(selected_port, 115200)) {
            m_is_connected = true;
            m_button_connect->set_label("Bağlantıyı Kes");
            m_statusbar->push(selected_port + " portuna 115200 baud ile bağlandı.");
            m_combo_ports->set_sensitive(false);
        } else {
            m_statusbar->push("Hata: " + selected_port + " portu açılamadı!");
        }
    }
}

void MainWindow::on_command_entry_activated() {
    if (!m_is_connected) {
        m_statusbar->push("Hata: Veri göndermek için önce bağlanmalısınız.");
        return;
    }
    
    std::string text_to_send = m_entry_command->get_text();
    if (text_to_send.empty()) return;

    std::cout << "Gönderilecek: " << text_to_send << std::endl;

    m_entry_command->set_text("");
}

void MainWindow::scan_for_ports()
{
    m_combo_ports->remove_all(); 

    HKEY hKey;
    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, TEXT("HARDWARE\\DEVICEMAP\\SERIALCOMM"), 0, KEY_QUERY_VALUE, &hKey) == ERROR_SUCCESS)
    {
        wchar_t valueName[255];
        wchar_t data[255];
        DWORD valueNameSize, dataSize, type;

        for (DWORD i = 0; ; ++i)
        {
            valueNameSize = sizeof(valueName) / sizeof(wchar_t);
            dataSize = sizeof(data);
            if (RegEnumValueW(hKey, i, valueName, &valueNameSize, NULL, &type, (LPBYTE)data, &dataSize) != ERROR_SUCCESS)
            {
                break; 
            }
            if (type == REG_SZ)
            {
                std::wstring ws(data);
                std::string portName(ws.begin(), ws.end());
                m_combo_ports->append(portName);
            }
        }
        RegCloseKey(hKey);
    }
    m_combo_ports->set_active(0);   
}
void MainWindow::on_scan_ports_button_clicked()
{
    scan_for_ports();
    m_statusbar->push("Port listesi yenilendi.");
}