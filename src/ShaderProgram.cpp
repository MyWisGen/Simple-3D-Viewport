#include<ShaderProgram.hpp>
#include <sys/stat.h>

#include <filesystem>
#include <fstream>
#include <sstream>

#include <vector>

namespace fs = std::filesystem;

inline static const std::unordered_map<std::string, GLShader::GLShaderType> GLShaderExtensionType = {
    {".vert", GLShader::GLShaderType::VERTEX},
    {".vs", GLShader::GLShaderType::VERTEX},
    {".frag", GLShader::GLShaderType::FRAGMENT},
    {".fs", GLShader::GLShaderType::FRAGMENT},
    {".tcs", GLShader::GLShaderType::TESS_CONTROL},
    {".tes", GLShader::GLShaderType::TESS_EVALUATION},
    {".geom", GLShader::GLShaderType::GEOMETRY},
    {".gs", GLShader::GLShaderType::GEOMETRY},
    {".comp", GLShader::GLShaderType::COMPUTE},
    {".cs", GLShader::GLShaderType::COMPUTE},
    {"", GLShader::GLShaderType::UNKNOWN}};

//Shader class constructor definition
ShaderProgram::ShaderProgram() : m_programID(0), m_linkStatus(false) {
  m_programID = glCreateProgram();
  if (m_programID == 0) {
    std::string msg = "ShaderProgram::Failed to create program object\n";
    throw GLProgramException(msg);
  }
}

ShaderProgram::ShaderProgram(std::initializer_list<const std::string> shaderFiles) : ShaderProgram() {
  int i = 0;
  m_shaderObjects.resize(shaderFiles.size());
  for (const std::string path : shaderFiles) {
    m_shaderObjects[i] = ReadShaderSource(path);
    CompileShader(m_shaderObjects[i]);
    i++;
  }
  LinkShaderProgram();
}

ShaderProgram::ShaderProgram(const std::string vertShaderPath,const std::string fragShaderPath) : ShaderProgram() {
  m_shaderObjects[0] = ReadShaderSource(vertShaderPath);
  m_shaderObjects[1] = ReadShaderSource(fragShaderPath);

  CompileShader(m_shaderObjects[0]);
  CompileShader(m_shaderObjects[1]);

  LinkShaderProgram();
};

// Shader class destructor definition
ShaderProgram::~ShaderProgram() {
  if (m_programID == 0)
    return;

  for (GLShader::GLShaderObject obj : m_shaderObjects) {
    glDeleteShader(obj.objectDesc);
  }

  m_shaderObjects.clear();
  glDeleteProgram(m_programID);
}

//Move semantics definition
ShaderProgram::ShaderProgram(ShaderProgram &&other) noexcept :
      m_programID(std::exchange(other.m_programID, 0)),
      m_linkStatus(std::exchange(other.m_linkStatus, false)),
      m_sourcePath(std::move(other.m_sourcePath)),
      m_shaderObjects(std::move(other.m_shaderObjects)) {
    other.m_sourcePath.clear();
    other.m_shaderObjects.clear(); 
}
ShaderProgram &ShaderProgram::operator=(ShaderProgram &&other) noexcept {
  // Self copy protection
  if (this == &other)
    return *this;
  if (m_programID != 0)
    glDeleteProgram(m_programID);

  m_programID = std::exchange(other.m_programID, 0);
  m_linkStatus = std::exchange(other.m_linkStatus, false);
  m_sourcePath = std::move(other.m_sourcePath);
  m_shaderObjects = std::move(other.m_shaderObjects);

  other.m_sourcePath.clear();
  other.m_shaderObjects.clear();

  return *this;
}

GLShader::GLShaderObject ShaderProgram::ReadShaderSource(const std::string &path){
  if (!FileExists(path)) {
    std::string msg = "ReadShaderSource::shader file not exists: " + path + "\n";
    throw GLProgramException(msg);
  };

  GLShader::GLShaderObject object;

  object.shaderType = GetShaderExtension(path);
  if (object.shaderType == GLShader::GLShaderType::UNKNOWN) {
    std::string msg = "GetShaderExtension::Unknown shader extension type\n";
    throw GLProgramException(msg);
  };

  std::ifstream readStream(path, std::ios::in);
  if (!readStream.is_open()) {
    std::string msg = "Error opening source file! -" + path;
    throw GLProgramException(msg);
  }
  if (!readStream) {
    std::string msg = "Error read stream not accesed" + path;
    throw GLProgramException(msg);
  }
  std::stringstream buffer;
  buffer << readStream.rdbuf();
  object.sourceCode = buffer.str();

  if (object.sourceCode.empty()) {
    std::string msg = "Error reading source file - File is empty! -" + path;
    throw GLProgramException(msg);
  }
  buffer.clear();
  return object;
}

void ShaderProgram::CompileShader(GLShader::GLShaderObject& shaderObject) {
  shaderObject.objectDesc = glCreateShader(shaderObject.shaderType);

  GLuint objectDesc = shaderObject.objectDesc;
  const char *source = shaderObject.sourceCode.c_str();
  glShaderSource(objectDesc, 1, &source, NULL);
  glCompileShader(objectDesc);

  int result = 0, logLength = 0;
  glGetShaderiv(objectDesc, GL_COMPILE_STATUS, &result);

  if (!result) {
    glGetShaderiv(objectDesc, GL_INFO_LOG_LENGTH, &logLength);
    std::vector<char> infoLog(logLength);
    glGetShaderInfoLog(objectDesc, logLength, NULL, infoLog.data());
    std::string msg = (std::string)"ERROR::SHADER::" + GetShaderTypeStr(shaderObject.shaderType) + (std::string)"::COMPILATION_FAILED\n" + infoLog.data() + "\n";
    glDeleteShader(objectDesc);
    shaderObject.objectDesc = 0;
    objectDesc = 0;
    throw GLProgramException(msg);
  }
}

void ShaderProgram::LinkShaderProgram() { 
  if (m_linkStatus) return;

  for (GLShader::GLShaderObject object : m_shaderObjects) {
    glAttachShader(m_programID, object.objectDesc);
  }

  glLinkProgram(m_programID);   
  GLint result = 0, logLength = 0;
  
  glGetProgramiv(m_programID, GL_LINK_STATUS, &result);
  if (!result) {
    glGetProgramiv(m_programID, GL_INFO_LOG_LENGTH, &logLength);
    std::vector<char> infoLog(logLength);
    glGetProgramInfoLog(m_programID, logLength, NULL, infoLog.data());
    std::string msg = (std::string) "ERROR::SHADER::PROGRAM::COMPILATION_FAILED\n" + infoLog.data() + "\n";
    glDeleteProgram(m_programID);
    m_programID = 0;
    for (GLShader::GLShaderObject &object : m_shaderObjects) {
      glDeleteShader(object.objectDesc);
    }
    m_shaderObjects.clear();
    throw GLProgramException(msg);
  }

  for (GLShader::GLShaderObject &object : m_shaderObjects) {
    glDeleteShader(object.objectDesc);
  }
  m_shaderObjects.clear();

  m_linkStatus = true;
}

void ShaderProgram::UseProgram() { 
    glUseProgram(m_programID); 
}

GLuint ShaderProgram::getProgramHandle() const { 
    return m_programID; 
};

bool ShaderProgram::isLinked() const { 
    return m_linkStatus; 
};

bool ShaderProgram::FileExists(const std::string &filePath) {
  return fs::exists(filePath) && fs::is_regular_file(filePath);
}

GLShader::GLShaderType ShaderProgram::GetShaderExtension(const std::string &filePath) {
  std::string fileExtension = fs::path(filePath).extension().string();
  auto it = GLShaderExtensionType.find(fileExtension);
  return it != GLShaderExtensionType.end() ? it->second: GLShader::GLShaderType::UNKNOWN;
}

std::string ShaderProgram::GetShaderTypeStr(GLShader::GLShaderType type) {
  switch (type) {
  case GLShader::GLShaderType::VERTEX:
    return "VERTEX";
    break;
  case GLShader::GLShaderType::FRAGMENT:
    return "FRAGMENT";
    break;
  case GLShader::GLShaderType::GEOMETRY:
    return "GEOMETRY";
    break;
  case GLShader::GLShaderType::TESS_EVALUATION:
    return "TESS_EVALUATION";
    break;
  case GLShader::GLShaderType::TESS_CONTROL:
    return "TESS_CONTROL";
    break;
  case GLShader::GLShaderType::COMPUTE:
    return "COMPUTE";
    break;
  default:
    std::string msg = "GetShaderTypeStr::Unknown shader type";
    throw GLProgramException(msg);
  }
}

