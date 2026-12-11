/*!
 * \file user_interface.h
 * \brief Разбор параметров командной строки.
 * \author Андриянов М.А.
 * \date 2026
 */
#pragma once

#include <cstdint>
#include <string>

/*!
 * \brief Настройки запуска программы.
 */
struct Options {
    std::string address;   //!< IPv4-адрес сервера.
    uint16_t port = 33333; //!< Порт сервера.
    std::string inputPath; //!< Текстовый файл исходных данных.
    std::string outputPath; //!< Двоичный файл результатов.
    std::string credentialsPath =
        "~/.config/vclient.conf"; //!< Файл с логином и паролем.
};

/*!
 * \brief Интерфейс командной строки на основе POSIX getopt_long.
 * \details Поддерживает короткие и длинные формы параметров: -h/--help,
 * -a/--address, -p/--port, -i/--input, -o/--output, -c/--config.
 */
class UserInterface {
public:
    /*!
     * \brief Разбирает командную строку.
     * \param argc число аргументов.
     * \param argv аргументы командной строки.
     * \return false, если нужно показать справку (нет аргументов или указан
     * -h), иначе true.
     * \throw InterfaceError неизвестный параметр, параметр без значения,
     * лишний аргумент, неверный порт или нет обязательного параметра.
     */
    bool parse(int argc, char* argv[]);

    /*!
     * \brief Доступ к результату разбора.
     * \return настройки запуска.
     */
    const Options& options() const;

    /*!
     * \brief Текст справки о параметрах программы.
     * \return справка.
     */
    static std::string usage();

private:
    Options opts; //!< Разобранные настройки.
};
