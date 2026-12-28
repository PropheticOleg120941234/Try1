#ifndef ENGINEVIEWPORT_H
#define ENGINEVIEWPORT_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions_4_1_Core>
#include <QOpenGLShaderProgram>
#include <QElapsedTimer>
#include <QTimer>
#include <vector>

#include <QKeyEvent>
#include <QMouseEvent>

#include "Camera.h"
#include "Mesh.h"
#include "GameObject.h"
#include "Shader.h"

class EngineViewport : public QOpenGLWidget, protected QOpenGLFunctions_4_1_Core {
    Q_OBJECT

public:
    explicit EngineViewport(QWidget* parent = nullptr);
    ~EngineViewport() override;

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    //void focusOutEvent(QFocusEvent* event) override;

public slots:
    // Эти функции Qt будет вызывать автоматически, когда мы будем двигать UI элементы
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

    void setRotationSpeed(int speed);
    void setFarPlane(double farValue);

private slots:
    void gameLoop(); // Наш собственный стабильный игровой цикл

private:
    void updatePhysics(double dt);
    void renderScene(double alpha);

    float rotationSpeed = 0.0f; // Начальная скорость (градусов в секунду)
    float farPlane = 100.0f;

    QPoint CenterPoint() const;

    // Переменные для фиксированного игрового цикла
    QTimer* frameTimer = nullptr; // Таймер, который будет пинать игровой цикл
    QElapsedTimer timer;          // Высокоточный замерщик прошедшего времени
    double accumulator = 0.0;
    const double FIXED_DT = 1.0 / 60.0; // Логика обновляется 60 раз в секунду

    std::vector<GameObject*> m_sceneObjects;

    // Объекты OpenGL
    Shader* shaderProgram = nullptr;

    /*unsigned int VAO = 0;
    unsigned int VBO = 0;

    unsigned int textureID = 0;*/
    Mesh* cubeMesh = nullptr;

    Camera* m_camera = nullptr;

    bool keys[1024] = { false };

    // Для расчета движения мыши
    QPoint lastMousePos;
    bool cursor_captured = false;
};

#endif // ENGINEVIEWPORT_H