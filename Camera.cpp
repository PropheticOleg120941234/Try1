#include "Camera.h"

Camera::Camera(QVector3D position, float yaw, float pitch)
    : m_position(position),
    m_worldUp(QVector3D(0.0f, 1.0f, 0.0f)),
    m_yaw(yaw),
    m_pitch(pitch)
{
    updateCameraVectors();
}

QMatrix4x4 Camera::GetViewMatrix() const {
    QMatrix4x4 view;
    //lookAt: (Где камера, Куда смотрит [Позиция + Вектор вперед], Где верх)
    view.lookAt(m_position, m_position + m_front, m_up);
    return view;
}

void Camera::ProcessKeyboard(CameraMovement direction, float deltaTime) {
    float velocity = movementSpeed * deltaTime;

    if (direction == CameraMovement::FORWARD)  m_position += m_front * velocity;
    if (direction == CameraMovement::BACKWARD) m_position -= m_front * velocity;
    if (direction == CameraMovement::LEFT)     m_position -= m_right * velocity;
    if (direction == CameraMovement::RIGHT)    m_position += m_right * velocity;
}

void Camera::ProcessMouseMovement(float xOffset, float yOffset, bool constrainPitch) {
    xOffset *= mouseSensitivity;
    yOffset *= mouseSensitivity;

    m_yaw   += xOffset;
    m_pitch += yOffset;

    // Защита от переворота головы "вверх ногами"
    if (constrainPitch) {
        if (m_pitch > 89.0f)  m_pitch = 89.0f;
        if (m_pitch < -89.0f) m_pitch = -89.0f;
    }

    updateCameraVectors();
}

void Camera::updateCameraVectors() {
    // Тригонометрический перевод углов Эйлера в 3D-вектор направления
    QVector3D front;
    front.setX(cos(qDegreesToRadians(m_yaw)) * cos(qDegreesToRadians(m_pitch)));
    front.setY(sin(qDegreesToRadians(m_pitch)));
    front.setZ(sin(qDegreesToRadians(m_yaw)) * cos(qDegreesToRadians(m_pitch)));
    m_front = front.normalized();

    // Пересчитываем векторы Right и Up на основе нового вектора Front
    m_right = QVector3D::crossProduct(m_front, m_worldUp).normalized();
    m_up    = QVector3D::crossProduct(m_right, m_front).normalized();
}