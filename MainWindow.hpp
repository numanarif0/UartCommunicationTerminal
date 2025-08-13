#pragma once
#include <gtkmm.h>
#include <iostream>
#include "serial.hpp"
#include <thread>      
#include <mutex>

class MainWindow
{
public:
    MainWindow();
    virtual ~MainWindow();

    Gtk::Window* get_window();

protected:
    void on_connect_button_clicked();
    void on_command_entry_activated();
    void scan_for_ports();
    void on_scan_ports_button_clicked();

    Glib::RefPtr<Gtk::Builder> m_builder;

    Gtk::Window* m_main_window = nullptr;
    Gtk::ComboBoxText* m_combo_ports = nullptr;
    Gtk::Button* m_button_connect = nullptr;
    Gtk::Button* m_button_scan_ports = nullptr;
    Gtk::TextView* m_log_view = nullptr;
    Gtk::Entry* m_entry_command = nullptr;
    Gtk::Statusbar* m_statusbar = nullptr;
    
    Serial m_serial_port;
    bool m_is_connected = false;
};