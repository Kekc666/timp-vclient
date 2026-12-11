/*!
 * \file data_reader.h
 * \brief Загрузка векторов из текстового файла.
 * \author Андриянов М.А.
 * \date 2026
 */
#pragma once

#include "vectors.h"

#include <cstdint>
#include <fstream>
#include <string>

/*!
 * \brief Читатель текстового файла исходных данных.
 * \details Первая строка файла — число векторов; каждая следующая строка —
 * длина вектора и его элементы типа int64_t через пробел.
 */
class DataReader {
public:
    /*!
     * \brief Открывает файл.
     * \param path путь к файлу.
     * \throw IOError файл не открыт.
     */
    explicit DataReader(const std::string& path);

    /*!
     * \brief Загружает все векторы.
     * \return список векторов.
     * \throw IOError число отсутствует или не помещается в int64_t, неверная
     * длина вектора или число векторов, лишние данные в конце файла.
     */
    VectorList read();

private:
    std::string path; //!< Путь к файлу для сообщений об ошибках.
    std::ifstream stream; //!< Входной поток.

    /*!
     * \brief Читает следующее число int64_t.
     * \param item описание числа для сообщения об ошибке.
     * \return прочитанное число.
     * \throw IOError число отсутствует или некорректно.
     */
    Number next(const std::string& item);

    /*!
     * \brief Читает длину (количество) в диапазоне minimum..UINT32_MAX.
     * \param item описание числа для сообщения об ошибке.
     * \param minimum наименьшее допустимое значение.
     * \return прочитанная длина.
     * \throw IOError значение вне диапазона.
     */
    uint32_t nextLength(const std::string& item, uint32_t minimum);
};
