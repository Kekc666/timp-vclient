/*!
 * \file communicator.h
 * \brief Клиентская часть сетевого протокола.
 * \author Андриянов М.А.
 * \date 2026
 */
#pragma once

#include "authenticator.h"
#include "vectors.h"

#include <cstddef>
#include <cstdint>
#include <string>

/*!
 * \brief TCP-соединение с сервером вычислений.
 * \details Порядок работы: connect(), authenticate(), calculate().
 * Сокет закрывается в деструкторе.
 */
class Communicator {
public:
    /*!
     * \brief Запоминает адрес сервера; соединение не устанавливается.
     * \param address IPv4-адрес сервера.
     * \param port порт сервера.
     */
    Communicator(const std::string& address, uint16_t port);

    /*!
     * \brief Закрывает сокет, если он был открыт.
     */
    ~Communicator();

    Communicator(const Communicator&) = delete;
    Communicator& operator=(const Communicator&) = delete;

    /*!
     * \brief Создает сокет с таймаутом приема 30 с и подключается к серверу.
     * \throw NetworkError неверный адрес или сервер недоступен.
     */
    void connect();

    /*!
     * \brief Проходит аутентификацию.
     * \param authenticator источник сообщения аутентификации.
     * \throw AuthError сервер ответил не «OK».
     * \throw NetworkError нет ответа сервера.
     */
    void authenticate(const Authenticator& authenticator);

    /*!
     * \brief Отправляет векторы и получает результат по каждому.
     * \param vectors векторы.
     * \return результаты в порядке следования векторов.
     * \throw NetworkError ошибка передачи или приема.
     */
    NumberVector calculate(const VectorList& vectors);

private:
    std::string address; //!< IPv4-адрес сервера.
    uint16_t port;       //!< Порт сервера.
    int sock = -1; //!< Дескриптор сокета, -1 до подключения.

    /*!
     * \brief Отправляет блок байт.
     * \param data данные.
     * \param size размер в байтах.
     * \param function вызывающая функция для сообщения об ошибке.
     * \throw NetworkError блок отправлен не полностью.
     */
    void transmit(const void* data, std::size_t size,
                  const std::string& function);

    /*!
     * \brief Получает блок байт заданного размера.
     * \param data буфер.
     * \param size размер в байтах.
     * \param function вызывающая функция для сообщения об ошибке.
     * \throw NetworkError ошибка приема, таймаут или неполный блок.
     */
    void receive(void* data, std::size_t size, const std::string& function);

    /*!
     * \brief Строка «адрес:порт» для сообщений.
     * \return адрес и порт сервера.
     */
    std::string endpoint() const;
};
