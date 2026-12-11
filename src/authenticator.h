/*!
 * \file authenticator.h
 * \brief Формирование сообщения аутентификации.
 * \author Андриянов М.А.
 * \date 2026
 */
#pragma once

#include <string>

/*!
 * \brief Хранит учетные данные и формирует сообщение аутентификации.
 * \details Сообщение: MSG = LOGIN || SALT16 || SHA-224(SALT16 || PASSWORD).
 * Соль формируется клиентом из 64 случайных бит.
 */
class Authenticator {
public:
    /*!
     * \param login логин клиента.
     * \param password пароль клиента.
     */
    Authenticator(const std::string& login, const std::string& password);

    /*!
     * \brief Загружает учетные данные из файла.
     * \details Первая строка файла — логин, вторая — пароль.
     * \param path путь к файлу.
     * \return объект с прочитанными учетными данными.
     * \throw IOError файл не открыт, нет второй строки, пустой логин или
     * пароль.
     */
    static Authenticator fromFile(const std::string& path);

    /*!
     * \brief Генерирует соль.
     * \return 16 шестнадцатеричных цифр (0–9, A–F), представляющих 64 случайных
     * бита.
     */
    static std::string generateSalt();

    /*!
     * \brief Вычисляет SHA-224 от строки salt || password.
     * \param salt соль SALT16.
     * \param password пароль.
     * \return хеш из 56 шестнадцатеричных цифр.
     */
    static std::string digest(const std::string& salt,
                              const std::string& password);

    /*!
     * \brief Сообщение аутентификации с новой случайной солью.
     * \return строка LOGIN || SALT16 || HASH.
     */
    std::string message() const;

    /*!
     * \brief Сообщение аутентификации с заданной солью.
     * \param salt соль SALT16.
     * \return строка LOGIN || SALT16 || HASH.
     */
    std::string message(const std::string& salt) const;

    /*!
     * \brief Логин клиента.
     * \return логин.
     */
    const std::string& login() const;

private:
    std::string userLogin;    //!< Логин.
    std::string userPassword; //!< Пароль.
};
