#!/bin/bash

BIN=$(realpath "${BIN:-./vclient}")
REPORT=$(realpath -m "${REPORT:-acceptance.log}")
SANDBOX=$(mktemp -d)
total=0
failures=0

cd "$SANDBOX" || exit 1
printf 'user\nP@ssW0rd\n' > good.conf
printf 'user\nnot-a-password\n' > badpass.conf
printf 'stranger\nP@ssW0rd\n' > stranger.conf
printf 'user\n' > oneline.conf
printf '2\n2 5 6\n1 -3\n' > vectors.txt

decode() {
    [ -f "$1" ] || return
    printf '%s:' "$(od -An -t u4 -N4 "$1" | tr -d ' ')"
    od -An -t d8 -j4 -w8 -v "$1" | tr -s ' \n' ' '
}

verdict() {
    total=$((total + 1))
    local status=OK
    [ "$1" = yes ] || { status=FAIL; failures=$((failures + 1)); }
    printf '[%s] %s %s\n' "$status" "$2" "$3"
    printf -- '--- %s %s\n$ %s\n%s\n=> %s\n\n' "$2" "$3" "$4" "$5" "$status" >> "$SANDBOX/report.tmp"
}

fails_with() {
    local code=$1 text=$2 id=$3 title=$4
    shift 4
    local out rc ok=no
    out=$("$@" 2>&1); rc=$?
    [ "$rc" -eq "$code" ] && [[ "$out" == *"$text"* ]] && ok=yes
    verdict "$ok" "$id" "$title" "$*" "$out [exit $rc]"
}

computes() {
    local data=$1 expected=$2 id=$3 title=$4
    shift 4
    printf "$data" > input.txt
    rm -f result.bin
    local out rc got ok=no
    out=$("$@" 2>&1); rc=$?
    got=$(decode result.bin)
    [ "$rc" -eq 0 ] && [ "$got" = "$expected" ] && ok=yes
    verdict "$ok" "$id" "$title" "$*" "${out}result.bin -> $got [exit $rc]"
}

run=("$BIN" -a 127.0.0.1)

fails_with 0 "Usage: vclient" A1 "Справка: запуск без аргументов" "$BIN"
fails_with 0 "Usage: vclient" A2 "Справка: ключ --help" "$BIN" --help
fails_with 0 "Usage: vclient" A3 "Справка: ключ -h среди параметров" "${run[@]}" -h -i vectors.txt

fails_with 1 "required option -i/--input is missing" B1 "Не указан входной файл" "${run[@]}" -o result.bin
fails_with 1 "unknown option '--verbose'" B2 "Неизвестный ключ" "${run[@]}" -i vectors.txt -o result.bin --verbose
fails_with 1 "invalid port '0'" B3 "Порт равен нулю" "${run[@]}" -p 0 -i vectors.txt -o result.bin
fails_with 1 "invalid port 'http'" B4 "Порт не число" "${run[@]}" -p http -i vectors.txt -o result.bin
fails_with 1 "option '-o' requires a value" B5 "Ключ без значения" "${run[@]}" -i vectors.txt -o
fails_with 1 "unexpected argument 'more'" B6 "Лишний аргумент" "${run[@]}" -i vectors.txt -o result.bin more

: > empty.txt
printf '1\n1 9223372036854775808\n' > overflow.txt
printf '1\n2 5 x\n' > letter.txt
printf '1\n4 1 2 3\n' > missing.txt
printf '1\n-2 1 2\n' > negative.txt
fails_with 1 "file 'absent.txt' cannot be opened" C1 "Входной файл отсутствует" "${run[@]}" -i absent.txt -o result.bin -c good.conf
fails_with 1 "vector count is missing" C2 "Входной файл пуст" "${run[@]}" -i empty.txt -o result.bin -c good.conf
fails_with 1 "element #1 of vector #1 is missing or is not an int64_t number" C3 "Число больше INT64_MAX" "${run[@]}" -i overflow.txt -o result.bin -c good.conf
fails_with 1 "element #2 of vector #1 is missing or is not an int64_t number" C4 "Буква вместо числа" "${run[@]}" -i letter.txt -o result.bin -c good.conf
fails_with 1 "element #4 of vector #1 is missing" C5 "Не хватает элементов вектора" "${run[@]}" -i missing.txt -o result.bin -c good.conf
fails_with 1 "length of vector #1 -2 is out of range" C6 "Отрицательная длина вектора" "${run[@]}" -i negative.txt -o result.bin -c good.conf
fails_with 1 "credentials file 'absent.conf' cannot be opened" C7 "Файл учетных данных отсутствует" "${run[@]}" -i vectors.txt -o result.bin -c absent.conf
fails_with 1 "must contain login and password on separate lines" C8 "В файле учетных данных нет пароля" "${run[@]}" -i vectors.txt -o result.bin -c oneline.conf
fails_with 1 "file 'nowhere/result.bin' cannot be created" C9 "Нельзя создать файл результатов" "${run[@]}" -i vectors.txt -o nowhere/result.bin -c good.conf

fails_with 1 "'300.1.1.1' is not a valid IPv4 address" D1 "Неверный IPv4-адрес" "$BIN" -a 300.1.1.1 -i vectors.txt -o result.bin -c good.conf
fails_with 1 "connection to 127.0.0.1:33334 failed: Connection refused" D2 "Сервер недоступен" "${run[@]}" -p 33334 -i vectors.txt -o result.bin -c good.conf
fails_with 1 "login 'user' rejected by 127.0.0.1:33333, reply 'ERR'" D3 "Неверный пароль" "${run[@]}" -i vectors.txt -o result.bin -c badpass.conf
fails_with 1 "login 'stranger' rejected by 127.0.0.1:33333, reply 'ERR'" D4 "Неизвестный логин" "${run[@]}" -i vectors.txt -o result.bin -c stranger.conf

mkdir -p home/.config && cp good.conf home/.config/vclient.conf
computes '3\n3 1 -2 3\n2 100 -50\n1 -7\n' "3: 2 50 -7 " E1 "Векторы с отрицательными числами" "${run[@]}" -i input.txt -o result.bin -c good.conf
computes '2\n1 -9223372036854775808\n1 9223372036854775807\n' "2: -9223372036854775808 9223372036854775807 " E2 "Границы int64_t" "${run[@]}" -i input.txt -o result.bin -c good.conf
computes '1\n2 4611686018427387904 4611686018427387903\n' "1: 9223372036854775807 " E3 "Сумма, равная INT64_MAX" "${run[@]}" -i input.txt -o result.bin -c good.conf
computes '1\n2 -4611686018427387904 -4611686018427387904\n' "1: -9223372036854775808 " E4 "Сумма, равная INT64_MIN" "${run[@]}" -i input.txt -o result.bin -c good.conf
computes "1\n10000$(printf ' -1%.0s' $(seq 10000))\n" "1: -10000 " E5 "Вектор из 10000 элементов" "${run[@]}" -i input.txt -o result.bin -c good.conf
computes '0\n' "0:" E6 "Нет векторов" "${run[@]}" -i input.txt -o result.bin -c good.conf
computes '1\n2 20 22\n' "1: 42 " E7 "Файл учетных данных по умолчанию" env HOME="$SANDBOX/home" "${run[@]}" -i input.txt -o result.bin
computes '1\n3 1 1 1\n' "1: 3 " E8 "Длинные имена ключей" "$BIN" --address 127.0.0.1 --port 33333 --input input.txt --output result.bin --config good.conf

{
    printf 'Приемочное тестирование vclient — %s\n\n' "$(date '+%d.%m.%Y %H:%M')"
    cat report.tmp
    printf 'Всего тестов: %d, ошибок: %d\n' "$total" "$failures"
} > "$REPORT"
printf 'Всего тестов: %d, ошибок: %d. Отчет: %s\n' "$total" "$failures" "$REPORT"
rm -rf "$SANDBOX"
exit $((failures > 0))
