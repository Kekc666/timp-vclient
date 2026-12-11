/*!
 * \file data_writer.h
 * \brief Сохранение результатов в двоичный файл.
 * \author Андриянов М.А.
 * \date 2026
 */
#pragma once

#include "vectors.h"

#include <fstream>
#include <string>

/*!
 * \brief Писатель двоичного файла результатов.
 * \details Формат: 4 байта uint32_t — количество результатов, далее по
 * 8 байт int64_t на каждый результат.
 */
class DataWriter {
public:
    /*!
     * \brief Создает файл.
     * \param path путь к файлу.
     * \throw IOError файл не создан.
     */
    explicit DataWriter(const std::string& path);

    /*!
     * \brief Сохраняет результаты.
     * \param results результаты вычислений.
     * \throw IOError ошибка записи.
     */
    void write(const NumberVector& results);

private:
    std::string path; //!< Путь к файлу для сообщений об ошибках.
    std::ofstream stream; //!< Выходной поток.
};
