/*!
 * \file main.cpp
 * \brief Главный модуль: создание объектов и обработка исключений.
 * \author Андриянов М.А.
 * \date 2026
 */
#include "authenticator.h"
#include "communicator.h"
#include "data_reader.h"
#include "data_writer.h"
#include "user_interface.h"

#include <exception>
#include <iostream>

namespace {

/*!
 * \brief Выполняет сеанс с сервером: аутентификацию и вычисления.
 * \param options настройки запуска.
 * \param vectors векторы для обработки.
 * \return результаты вычислений.
 */
NumberVector process(const Options& options, const VectorList& vectors)
{
    const Authenticator authenticator =
        Authenticator::fromFile(options.credentialsPath);
    Communicator communicator(options.address, options.port);
    communicator.connect();
    communicator.authenticate(authenticator);
    return communicator.calculate(vectors);
}

}

/*!
 * \brief Точка входа: разбор параметров, чтение данных, обмен с сервером,
 * запись результатов.
 * \param argc число аргументов.
 * \param argv аргументы командной строки.
 * \return 0 — успех или выдана справка, 1 — ошибка.
 */
int main(int argc, char* argv[])
{
    try {
        UserInterface ui;
        if (!ui.parse(argc, argv)) {
            std::cout << UserInterface::usage();
            return 0;
        }
        const Options& options = ui.options();
        const VectorList vectors = DataReader(options.inputPath).read();
        const NumberVector results = process(options, vectors);
        DataWriter(options.outputPath).write(results);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
        return 1;
    }
}
