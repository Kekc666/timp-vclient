/*!
 * \file vectors.h
 * \brief Типы числовых данных клиента.
 * \author Андриянов М.А.
 * \date 2026
 */
#pragma once

#include <cstdint>
#include <vector>

//! Число, используемое в векторах, при передаче и в результатах (вариант 22 —
//! int64_t).
using Number = int64_t;

//! Вектор чисел; также используется для хранения результатов вычислений.
using NumberVector = std::vector<Number>;

//! Список векторов из файла исходных данных.
using VectorList = std::vector<NumberVector>;
