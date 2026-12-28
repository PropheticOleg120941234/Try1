#include "EngineViewport.h"
#include <QMatrix4x4>
#include <algorithm>
#include <QtMath>
#include <QCursor>
#include <QApplication>

//#include <iostream>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Сигнатура функции ClipCursor из официальной документации Microsoft
typedef BOOL(WINAPI* PFN_ClipCursor)(const RECT*);

void SafeClipCursor(const RECT* lpRect) {
    // Динамически загружаем системную библиотеку, где живет управление курсором
    HMODULE hUser32 = GetModuleHandleA("user32.dll");
    if (hUser32) {
        // Ищем адрес функции по её классическому системному имени "ClipCursor"
        PFN_ClipCursor pClipCursor = (PFN_ClipCursor)GetProcAddress(hUser32, "ClipCursor");
        if (pClipCursor) {
            pClipCursor(lpRect); // Вызываем системную функцию напрямую в обход компилятора
        }
    }
}
#endif

// Исходный код вершинного шейдера (задает координаты)
const char* vertexShaderSource = R"(
    #version 410 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec2 aTexCoord; // Новый атрибут!

    out vec2 TexCoord; // Передаем координаты во фрагментный шейдер

    uniform mat4 transform;

    void main() {
        gl_Position = transform * vec4(aPos, 1.0);
        TexCoord = aTexCoord; // Просто пробрасываем данные дальше
    }
)";

// Фрагментный шейдер (красит пиксели на основе картинки)
const char* fragmentShaderSource = R"(
    #version 410 core
    out vec4 FragColor;

    in vec2 TexCoord; // Получаем координаты из вершинного шейдера

    uniform sampler2D ourTexture; // Наша текстура (объект-сэмплер)

    void main() {
        // Читаем цвет пикселя из текстуры ourTexture по координатам TexCoord
        FragColor = texture(ourTexture, TexCoord);
    }
)";

EngineViewport::EngineViewport(QWidget* parent) : QOpenGLWidget(parent) {
    setFocusPolicy(Qt::StrongFocus); // Разрешаем виджету принимать фокус клавиатуры
    setMouseTracking(true);          // Ловим движения мыши, даже если кнопки не зажаты

    m_camera = new Camera(QVector3D(0.0f, 0.0f, 3.5f));

    timer.start();
}

EngineViewport::~EngineViewport() {
    for (auto* obj : m_sceneObjects) {
        delete obj;
    }
    m_sceneObjects.clear();
    makeCurrent(); // Активируем контекст OpenGL перед удалением ресурсов из GPU
    delete shaderProgram;
    delete cubeMesh;
    doneCurrent();

    delete m_camera;
}

void EngineViewport::initializeGL() {
    initializeOpenGLFunctions(); // Связываем функции OpenGL с драйвером ОС
    glEnable(GL_DEPTH_TEST);     // Включаем Z-буфер глубины

    // 1. Создаем и компилируем шейдерную программу
    shaderProgram = new Shader(":/basic.vert", ":/basic.frag");

    float cubeVertices[] = {
        // Координаты позиций // Текстурные координаты (U, V)
        // Задняя грань
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

        // Передняя грань
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

        // Левая грань
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

        // Правая грань
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

        // Нижняя грань
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

        // Верхняя грань
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
    };

    cubeMesh = new Mesh(cubeVertices, 36, ":/container.jpg", true);

    GameObject* floorObj = new GameObject("Floor", cubeMesh);
    floorObj->transform.position = QVector3D(0.0f, -1.5f, 0.0f);
    floorObj->transform.scale = QVector3D(10.0f, 0.2f, 10.0f); // Растягиваем куб в плоский пол
    m_sceneObjects.push_back(floorObj);

    GameObject* spinningCube = new GameObject("Cube1", cubeMesh);
    spinningCube->transform.position = QVector3D(0.0f, 0.5f, 0.0f);
    spinningCube->rotationSpeed = QVector3D(22.5f, 45.0f, 0.0f);
    m_sceneObjects.push_back(spinningCube);

    timer.restart();

    frameTimer = new QTimer(this);
    // Связываем сигнал таймера с нашим игровым циклом gameLoop
    connect(frameTimer, &QTimer::timeout, this, &EngineViewport::gameLoop);

    // Заставляем таймер срабатывать как можно чаще (0 мс означает "вызывать при любой свободной итерации")
    // Это дает максимальный FPS, но управление временем теперь полностью наше
    frameTimer->start(0);
}

void EngineViewport::resizeGL(int w, int h) {
    glViewport(0, 0, w, h); // Обновляем область отрисовки при изменении размера окна
}

void EngineViewport::paintGL() {
    renderScene(accumulator / FIXED_DT);
}

void EngineViewport::updatePhysics(double dt) {
    float delta = static_cast<float>(dt);

    // Обновляем состояние каждого элемента на сцене
    for (auto* entity : m_sceneObjects) {
        entity->update(delta);
    }

    // Движение вперед-назад
    if (keys[Qt::Key_W]) m_camera->ProcessKeyboard(CameraMovement::FORWARD, static_cast<float>(dt));
    if (keys[Qt::Key_S]) m_camera->ProcessKeyboard(CameraMovement::BACKWARD, static_cast<float>(dt));
    if (keys[Qt::Key_A]) m_camera->ProcessKeyboard(CameraMovement::LEFT, static_cast<float>(dt));
    if (keys[Qt::Key_D]) m_camera->ProcessKeyboard(CameraMovement::RIGHT, static_cast<float>(dt));
}

void EngineViewport::renderScene(double alpha) {
    glClearColor(0.15f, 0.15f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 2. МАТРИЦА ВИДА (НАША КАМЕРА): Рассчитываем взгляд (Категория 1)
    QMatrix4x4 view = m_camera->GetViewMatrix();
    //view.setToIdentity();

    // 3. МАТРИЦА ПРОЕКЦИИ
    QMatrix4x4 projection;
    projection.setToIdentity();
    float aspectRatio = static_cast<float>(width()) / std::max(1, height());
    projection.perspective(45.0f, aspectRatio, 0.1f, farPlane);

    // Собираем конвейер
    QMatrix4x4 viewProj = projection * view;

    shaderProgram->bind();
    float interpAlpha = static_cast<float>(alpha);

    for (auto* entity : m_sceneObjects) {
        entity->draw(shaderProgram, viewProj, interpAlpha);
    }

    shaderProgram->release();
}

void EngineViewport::gameLoop() {
    // 1. Считаем чистую разницу времени
    double rawFrameTime = timer.restart() / 1000.0;
    if (rawFrameTime > 0.25) rawFrameTime = FIXED_DT;

    accumulator += rawFrameTime;

    // 2. Стабильный шаг физики
    while (accumulator >= FIXED_DT) {
        updatePhysics(FIXED_DT);
        accumulator -= FIXED_DT;
    }

    // 3. Принудительно заставляем Qt вызвать paintGL прямо сейчас, без откладывания в долгий ящик
    update();
}

void EngineViewport::setRotationSpeed(int speed) {
    m_sceneObjects[1]->rotationSpeed = QVector3D(speed * 0.5f, speed, 0.0f);
}

void EngineViewport::setFarPlane(double farValue) {
    this->farPlane = static_cast<float>(farValue);
}

void EngineViewport::keyPressEvent(QKeyEvent* event) {
    if (cursor_captured && event->key() == Qt::Key_Escape) {
        this->releaseMouse();
        unsetCursor(); // Возвращаем обычную стрелочку мыши
        cursor_captured = false;
#ifdef _WIN32
        SafeClipCursor(NULL); // Снимаем ограничение с курсора
#endif
        return;
    }

    if (!cursor_captured) return;

    int key = event->key();
    QString text = event->text().toLower(); // Переводим в нижний регистр (маленькие буквы)

    // Проверяем английские коды ИЛИ русские символы в text()
    if (key == Qt::Key_W || text == "ц") keys[Qt::Key_W] = true;
    if (key == Qt::Key_A || text == "ф") keys[Qt::Key_A] = true;
    if (key == Qt::Key_S || text == "ы") keys[Qt::Key_S] = true;
    if (key == Qt::Key_D || text == "в") keys[Qt::Key_D] = true;
}

void EngineViewport::keyReleaseEvent(QKeyEvent* event) {
    int key = event->key();
    QString text = event->text().toLower();

    if (key == Qt::Key_W || text == "ц") keys[Qt::Key_W] = false;
    if (key == Qt::Key_A || text == "ф") keys[Qt::Key_A] = false;
    if (key == Qt::Key_S || text == "ы") keys[Qt::Key_S] = false;
    if (key == Qt::Key_D || text == "в") keys[Qt::Key_D] = false;
}

QPoint EngineViewport::CenterPoint() const {
    int centerX = width() / 2;
    int centerY = height() / 2;

    // 1. Переводим локальный центр окна в глобальные координаты экрана
    QPoint localCenter(centerX, centerY);
    QPoint globalCenter = mapToGlobal(localCenter);

    // 2. КРИТИЧЕСКИЙ КОРРЕКТИРОВЩИК ДЛЯ WINDOWS:
    // Умножаем координаты на коэффициент масштабирования вашего монитора (например, 1.25)
    /*double dpr = devicePixelRatioF();
    QPoint physicalCenter(static_cast<int>(globalCenter.x() * dpr),
                          static_cast<int>(globalCenter.y() * dpr));*/

    // 3. Телепортируем мышь СТРОГО в физический центр матрицы
    return globalCenter;
}

void EngineViewport::mouseMoveEvent(QMouseEvent* event) {

    if (!cursor_captured) return;
    // Если это первый кадр — просто запоминаем позицию мыши без рывка камеры

    // Считаем разницу, на сколько пикселей сдвинулась мышь

    float xOffset = event->pos().x() - width() / 2;
    float yOffset = height() / 2 - event->pos().y(); // Переворачиваем Y, так как в окнах он идет сверху вниз

    if (xOffset == 0 && yOffset == 0) {
        QCursor::setPos(CenterPoint());
        return;
    }

    m_camera->ProcessMouseMovement(xOffset, yOffset);

    QCursor::setPos(CenterPoint());
}

void EngineViewport::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        if (cursor_captured) return;
        cursor_captured = true;
        // Скрываем курсор и привязываем его к нашему 3D-окну

        setCursor(Qt::BlankCursor);
        this->setFocus(Qt::MouseFocusReason); // должна стоять раньше чем
        this->grabMouse();                    // <- эта

        // Центрируем курсор в нашем окне при первом клике
        QCursor::setPos(CenterPoint());

#ifdef _WIN32
        QPoint topLeft = mapToGlobal(QPoint(0, 0));
        QPoint bottomRight = mapToGlobal(QPoint(width(), height()));

        RECT rect;
        rect.left = topLeft.x();
        rect.top = topLeft.y();
        rect.right = bottomRight.x();
        rect.bottom = bottomRight.y();

        SafeClipCursor(&rect); // Используем нашу безопасную обертку
#endif

        //lastMousePos = CenterPoint();
    }
}

/*void EngineViewport::focusOutEvent(QFocusEvent* event) { // iweujhfiwueqwdqw3ed
    std::cout << "focusOutEvent" << std::endl;
    if (cursor_captured) {
        this->setFocus(Qt::MouseFocusReason);
    }
}*/