#include "Shader.h"
#include <QDebug>

Shader::Shader(const QString& vertexPath, const QString& fragmentPath) {
    m_program = new QOpenGLShaderProgram();

    if (!m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, vertexPath)) {
        qDebug() << "Ошибка компиляции вершинного шейдера:" << vertexPath << m_program->log();
    }

    if (!m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, fragmentPath)) {
        qDebug() << "Ошибка компиляции фрагментного шейдера:" << fragmentPath << m_program->log();
    }

    if (!m_program->link()) {
        qDebug() << "Ошибка линковки шейдерной программы:" << m_program->log();
    }
}

Shader::~Shader() {
    delete m_program;
}

void Shader::bind() { if (m_program) m_program->bind(); }
void Shader::release() { if (m_program) m_program->release(); }
void Shader::setInt(const char* name, int value) { if (m_program) m_program->setUniformValue(name, value); }
void Shader::setFloat(const char* name, float value) { if (m_program) m_program->setUniformValue(name, value); }
void Shader::setVec2(const char* name, const QVector2D& value) { if (m_program) m_program->setUniformValue(name, value); }
void Shader::setVec3(const char* name, const QVector3D& value) { if (m_program) m_program->setUniformValue(name, value); }
void Shader::setMat4(const char* name, const QMatrix4x4& value) { if (m_program) m_program->setUniformValue(name, value); }