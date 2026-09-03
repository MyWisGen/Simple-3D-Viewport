#pragma once

#include <GLAD/glad.h>
#include <glm/glm.hpp>
#include <Vector>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>
#include <map>


class GLProgramException : public std::runtime_error {
public:
  GLProgramException(const std::string &msg) : std::runtime_error(msg) {}
};

namespace GLShader {
enum GLShaderType { 
    VERTEX = GL_VERTEX_SHADER, 
    FRAGMENT = GL_FRAGMENT_SHADER,
    GEOMETRY = GL_GEOMETRY_SHADER,
    TESS_CONTROL = GL_TESS_CONTROL_SHADER,
    TESS_EVALUATION = GL_TESS_EVALUATION_SHADER,
    COMPUTE = GL_COMPUTE_SHADER,
    UNKNOWN
};

struct GLShaderObject {
  GLuint objectDesc = 0;
  GLShaderType shaderType = GLShaderType::UNKNOWN;
  std::string sourceCode;
    };
}; // namespace GLShader


class ShaderProgram {
private:
  GLuint m_programID;
  bool m_linkStatus;
  std::vector<std::string> m_sourcePath;
  std::vector<GLShader::GLShaderObject> m_shaderObjects;

  int GetUniformLocation(std::string name);

  static GLShader::GLShaderType GetShaderExtension(const std::string &filePath);
  static bool FileExists(const std::string &filePath);
  static std::string GetShaderTypeStr(GLShader::GLShaderType type);

public:
  ShaderProgram();
  ShaderProgram(std::initializer_list<const std::string> shaderPath);
  ShaderProgram(const std::string vertShaderPath, const std::string fragShaderPath);
  ~ShaderProgram();

  ShaderProgram(const ShaderProgram &other) = delete;
  ShaderProgram &operator=(const ShaderProgram &other) = delete;

  ShaderProgram(ShaderProgram &&other) noexcept;
  ShaderProgram &operator=(ShaderProgram &&other) noexcept;

  GLShader::GLShaderObject ReadShaderSource(const std::string &path);
  void CompileShader(GLShader::GLShaderObject &shaderObject);
  void LinkShaderProgram();

  GLuint getProgramHandle() const;

  bool isLinked() const;

  void bindAttribLocation(GLuint location, std::string *name);
  void bindFragDataLocation(GLuint location, std::string *name);

  void setUniform(std::string name, float x, float y, float z);
  void setUniform(std::string name, const glm::vec2 &v);
  void setUniform(std::string name, const glm::vec3 &v);
  void setUniform(std::string name, const glm::vec4 &v);
  void setUniform(std::string name, const glm::mat4 &m);
  void setUniform(std::string name, const glm::mat3 &m);
  void setUniform(std::string name, float val);
  void setUniform(std::string name, int val);
  void setUniform(std::string name, bool val);
  void setUniform(std::string name, GLuint val);

  void findUniformLocations();

  void printActiveUniforms();
  void printActiveUniformBlocks();
  void printActiveAttribs();
  const char *getTypeString(GLenum type);

  void UseProgram();


};