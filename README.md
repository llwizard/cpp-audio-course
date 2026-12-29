# C++ через звук

[Чек-лист и место остановки](PROGRESS.md) · [Как проходят занятия](AGENTS.md)

[Послушай три тона](examples/A1.wav). Какие два совпадают по высоте? В [первом задании](labs/A1-Cycle/lesson.md) ты получишь их из массива `float`. В A6 соберёшь [синтезатор бочки](examples/A6.wav). Финальный проект — стереоэхо на JUCE.

```bash
cd ~/Projects/cpp-audio-course
./course example A1
./course next
./course watch A1
```

Напиши две функции в [Cycle.cpp](labs/A1-Cycle/Cycle.cpp). При сохранении запустятся [тесты](labs/A1-Cycle/tests.cpp). Выйди из проверки через Ctrl+C и послушай свой результат.

```bash
./course listen A1 --play
```

В [коде опыта](tools/listen/A1.cpp) поменяй длину первого периода с 96 на 192 и запусти прослушивание ещё раз. Что изменилось?

[Конспект по звуку](theory/README.md) · [Частота и 48 кГц](theory/README.md#rate) · [Громкость](theory/README.md#gain) · [Стерео и PCM16](theory/README.md#bits)

## Маршрут

[Семь задач по алгоритмам на звуке](practice/algorithms.md) встроены в маршрут от P2 до раздела 07. У каждой есть разбор на бумаге, тесты и сравнение на слух.

| Что сделаешь | Задания | Послушать |
|---|---|---|
| Сгенерируешь тон | [A1 Период](labs/A1-Cycle/lesson.md) · [A2 Синус](labs/A2-Sine/lesson.md) | [Биения](examples/A2.wav) |
| Уберёшь щелчки и наложишь звук | [A3 Уровень](labs/A3-Level/lesson.md) · [Overlay](practice/overlay/README.md) | [Края сигнала](examples/A3.wav) |
| Развернёшь и обрежешь фрагмент | [P1 Reverse](practice/reverse/lesson.md) · [P2 Trim](practice/trim/lesson.md) · [D1 Пики](practice/peaks/lesson.md) | [Разворот](examples/P1.wav) · [Паузы](examples/P2.wav) |
| Разделишь стереоканалы, склеишь записи и добавишь эхо | [P3 Stereo](practice/stereo/lesson.md) · [P4 Crossfade](practice/crossfade/lesson.md) · [D2 Кольцо](practice/history/lesson.md) · [P5 Delay](practice/delay/lesson.md) | [Каналы](examples/P3.wav) · [Переход](examples/P4.wav) · [Эхо](examples/P5.wav) |
| Расположишь тон в стереополе | [A4 Панорама](labs/A4-Stereo/lesson.md) · [D3 Интерполяция](practice/interpolate/lesson.md) | [Слева направо](examples/A4.wav) |
| Соберёшь бочку из синуса и щелчка | [A5 Скорость](labs/A5-Playback/lesson.md) · [A6 Синтез удара](labs/A6-Hit/lesson.md) · [D4 Среднее](practice/average/lesson.md) | [Четыре удара](examples/A6.wav) |
| Измеришь уровень и сгладишь скачки | [01.01 PCM16](labs/01.01-Pcm16/lesson.md) · [01.02 Пик и RMS](labs/01.02-Meter/lesson.md) · [01.03 Усиление](labs/01.03-Ramp/lesson.md) | [Переходы](examples/01.03.wav) |
| Изменишь длину стереозаписи | [02.01 Срез](labs/02.01-StereoView/lesson.md) · [02.02 Буфер](labs/02.02-Buffer/lesson.md) | [Обмен каналов](examples/02.01.wav) |
| Запишешь петлю и сведёшь дорожки | [03.01 Лупер](labs/03.01-Looper/lesson.md) · [03.02 Микшер](labs/03.02-Mixer/lesson.md) | [Наложение](examples/03.01.wav) |
| Сохранишь и обработаешь файл | [04.01 WAV](labs/04.01-Wave/lesson.md) · [04.02 Нормализация](labs/04.02-Master/lesson.md) | [Затухание](examples/04.02.wav) |
| Соберёшь четырёхголосный синтезатор | [05.01 Осциллятор](labs/05.01-Osc/lesson.md) · [06.01 ADSR](labs/06.01-Envelope/lesson.md) · [06.02 Голоса](labs/06.02-Synth/lesson.md) | [Синус и пила](examples/05.01.wav) |
| Обработаешь тембр и отражения | [07.01 Фильтр](labs/07.01-LowPass/lesson.md) · [D5 Свёртка](practice/convolution/lesson.md) | [Отражения](examples/D5.wav) |
| Настроишь эхо и уберёшь тон из спектра | [07.02 Эхо](labs/07.02-Delay/lesson.md) · [D6 FFT](practice/spectrum/lesson.md) | [Спектр](examples/D6.wav) |
| Обработаешь динамику и сравнишь скорость двух микшеров | [07.03 Компрессор](labs/07.03-Compressor/lesson.md) · [D7 SIMD](practice/simd/lesson.md) | [Микшер](examples/D7.wav) |
| Привяжешь громкость к кадрам | [08.01 Команды](labs/08.01-Queue/lesson.md) · [08.02 Автоматизация](labs/08.02-Automation/lesson.md) | [Смена уровня](examples/08.02.wav) |
| Соберёшь плагин JUCE | [09.01 Стереоэхо](labs/09.01-PingPong/lesson.md) · [09.02 Пресеты](plugin/09.02.md) · [10.01 VST3](plugin/10.01.md) | [Стереоэхо](examples/09.01.wav) |

## Практика

После A3 пройди [пять задач на массивы](practice/README.md). [Конспект в дорогу](theory/A1-A3-telegram.md) · [Повторение A1–A3, Beats и Overlay](theory/review-A1-A3.md).

`./course` показывает прогресс. Для одного задания доступны `lesson`, `contract`, `hint`, `test` и `watch`. Без номера откроется первое незачтённое задание.

- `./course std` покажет раздел «Перед кодом» для текущего задания. Например, `./course std P2` подскажет, чем сдвигать перекрывающиеся участки и в каких единицах передавать длину. В `lesson` и `next` эти рекомендации уже есть.
- `./course example A2` проигрывает готовый пример. `./course listen A2` записывает твою версию в `.build/listen/A2.wav`. Добавь `--play` для воспроизведения.
- `./course render` после 04.01 и 06.02 создаёт `.build/chords.wav`. После 04.02 обработай файл через `./course master .build/chords.wav`. Результат в `.build/master.wav`.
- `./course plugin` проверяет процессор и собирает VST3 и Standalone. [Проверка в DAW](plugin/10.01.md).

В A1–A6, P1–P5 и D1–D7 пиши код в `.cpp`, в числовых разделах labs — в заголовках заданий. В JUCE работай в `plugin/Processor.cpp`. Сохраняй сигнатуры, добавляй свои случаи в `tests.cpp`. Пустые заготовки ожидаемо проваливают часть тестов.

<details>
<summary>Как устроена проверка</summary>

`./course test --all` проверяет 38 заданий. Зачёты в `.progress` учитывают изменения кода, тестов и зависимостей. [Код опытов](tools/listen/) можно менять свободно. Все [примеры](examples/) записаны при 48 кГц. Терминал показывает пик до ограничения выходного сигнала.

Учебный код собирается с C++20, ASan и UBSan, без исключений и RTTI. `RT` отслеживает вызовы C++ `new` и `new[]` в проверяемом потоке. Прямой `malloc`, блокировки и время работы требуют отдельной проверки. Для JUCE используется CMake и тестовый хост без звуковой карты.

</details>

<details>
<summary>Подготовка Linux на другом компьютере</summary>

На этой машине всё подготовлено в каталоге курса. Для основных упражнений нужны Linux, Python 3 и g++ с поддержкой C++20 и библиотеками санитайзеров. Переменная CXX позволяет выбрать компилятор. Для переноса JUCE-части на другой Linux понадобятся библиотеки разработки ALSA, X11, Xrandr, Xinerama, Xcursor, FreeType, fontconfig, OpenGL и pkg-config. Локально CMake и Ninja лежат в .deps/env, исходники JUCE 8.0.6 — в .deps/JUCE. Если этих каталогов нет, их можно воссоздать из корня курса.

```bash
python3 -m venv .deps/env
.deps/env/bin/python -m pip install cmake==3.31.6 ninja
git clone --depth 1 --branch 8.0.6 https://github.com/juce-framework/JUCE.git .deps/JUCE
./course test 09.02
```

Первая сборка JUCE может занять несколько минут. Для ограничения памяти можно задать JOBS=2. При переносе копируй исходники без .build и .deps. В этих каталогах есть привязанные к машине пути.

</details>
