#ifndef CAMERA_H
#define CAMERA_H

#include <QVector3D>
#include <QMatrix4x4>
#include <QtMath>

// Направления движения, чтобы не привязывать логику WASD к конкретным кнопкам внутри камеры
enum class CameraMovement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
};

class Camera {
public:
    // Конструктор: принимает стартовую позицию, yaw (горизонтальный поворот) и pitch (наклон)
    explicit Camera(QVector3D position = QVector3D(0.0f, 0.0f, 0.0f),
                    float yaw = -90.0f,
                    float pitch = 0.0f);

    // Возвращает готовую матрицу вида (View Matrix) для шейдера
    QMatrix4x4 GetViewMatrix() const;

    // Метод для обработки нажатий клавиш WASD
    void ProcessKeyboard(CameraMovement direction, float deltaTime);

    // Метод для обработки движений мыши
    void ProcessMouseMovement(float xOffset, float yOffset, bool constrainPitch = true);

    // Настройки камеры
    float movementSpeed = 2.5f;
    float mouseSensitivity = 0.1f;

private:
    // Внутренний пересчет векторов направления на основе углов Эйлера
    void updateCameraVectors();

    // Позиция и векторы локальной системы координат
    QVector3D m_position;
    QVector3D m_front;
    QVector3D m_up;
    QVector3D m_right;
    QVector3D m_worldUp;

    // Углы Эйлера (в градусах)
    float m_yaw;
    float m_pitch;
};

#endif // CAMERA_H