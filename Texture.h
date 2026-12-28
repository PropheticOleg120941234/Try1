#ifndef TEXTURE_H
#define TEXTURE_H

#include <QOpenGLFunctions_4_1_Core>
#include <QString>

class Texture : protected QOpenGLFunctions_4_1_Core {
public:
    explicit Texture(const QString& path, bool isPixelArt = false);
    ~Texture();

    // Запрещаем копирование, чтобы не удалить ID текстуры в видеокарте дважды
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(unsigned int slot = 0);
    void unbind();

private:
    unsigned int m_textureID = 0;
};

#endif // TEXTURE_H
