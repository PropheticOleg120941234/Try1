#ifndef SHADER_H
#define SHADER_H

#include <QOpenGLShaderProgram>
#include <QMatrix4x4>
#include <QVector3D>
#include <QVector2D>
#include <QString>

class Shader {
public:
    Shader(const QString& vertexPath, const QString& fragmentPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void bind();
    void release();

    void setInt(const char* name, int value);
    void setFloat(const char* name, float value);
    void setVec2(const char* name, const QVector2D& value);
    void setVec3(const char* name, const QVector3D& value);
    void setMat4(const char* name, const QMatrix4x4& value);

private:
    QOpenGLShaderProgram* m_program = nullptr;
};

#endif // SHADER_H
