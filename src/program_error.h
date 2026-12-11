/*!
 * \file program_error.h
 * \brief Классы исключений программы.
 * \author Андриянов М.А.
 * \date 2026
 */
#pragma once

#include <stdexcept>
#include <string>

/*!
 * \brief Общий предок всех исключений программы.
 * \details Сообщение имеет вид «Тип [функция]: описание», где описание
 * содержит значения параметров, вызвавших ошибку.
 */
class ProgramError : public std::runtime_error {
public:
    /*!
     * \param type название типа ошибки.
     * \param function функция, в которой возникла ошибка.
     * \param message подробности ошибки.
     */
    ProgramError(const std::string& type, const std::string& function,
                 const std::string& message)
        : std::runtime_error(type + " [" + function + "]: " + message)
    {
    }
};

/*!
 * \brief Неверные параметры командной строки.
 */
class InterfaceError : public ProgramError {
public:
    /*!
     * \param function функция, в которой возникла ошибка.
     * \param message подробности ошибки.
     */
    InterfaceError(const std::string& function, const std::string& message)
        : ProgramError("InterfaceError", function, message)
    {
    }
};

/*!
 * \brief Ошибка работы с файлами.
 */
class IOError : public ProgramError {
public:
    /*!
     * \param function функция, в которой возникла ошибка.
     * \param message подробности ошибки.
     */
    IOError(const std::string& function, const std::string& message)
        : ProgramError("IOError", function, message)
    {
    }
};

/*!
 * \brief Ошибка сетевого взаимодействия.
 */
class NetworkError : public ProgramError {
public:
    /*!
     * \param function функция, в которой возникла ошибка.
     * \param message подробности ошибки.
     */
    NetworkError(const std::string& function, const std::string& message)
        : ProgramError("NetworkError", function, message)
    {
    }
};

/*!
 * \brief Ошибка аутентификации на сервере.
 */
class AuthError : public ProgramError {
public:
    /*!
     * \param function функция, в которой возникла ошибка.
     * \param message подробности ошибки.
     */
    AuthError(const std::string& function, const std::string& message)
        : ProgramError("AuthError", function, message)
    {
    }
};
