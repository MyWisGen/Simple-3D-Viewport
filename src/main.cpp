#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <GLM/gtc/matrix_transform.hpp>
#include <GLM/gtc/type_ptr.hpp>

#include <ShaderProgram.hpp>
#include <iostream>
#include <string>

float cube8v_pos[] = {
    -0.5f, -0.5f, -0.5f, // 0: задн€€ нижн€€ лева€
    0.5f,  -0.5f, -0.5f, // 1: задн€€ нижн€€ права€
    0.5f,  0.5f,  -0.5f, // 2: задн€€ верхн€€ права€
    -0.5f, 0.5f,  -0.5f, // 3: задн€€ верхн€€ лева€
    -0.5f, -0.5f, 0.5f,  // 4: передн€€ нижн€€ лева€
    0.5f,  -0.5f, 0.5f,  // 5: передн€€ нижн€€ права€
    0.5f,  0.5f,  0.5f,  // 6: передн€€ верхн€€ права€
    -0.5f, 0.5f,  0.5f   // 7: передн€€ верхн€€ лева€
};
float cube8v_col[] = {
    1.0f, 1.0f, 1.0f, // 0: задн€€ нижн€€ лева€
    1.0f, 1.0f, 1.0f, // 1: задн€€ нижн€€ права€
    1.0f, 1.0f, 1.0f, // 2: задн€€ верхн€€ права€
    1.0f, 1.0f, 1.0f, // 3: задн€€ верхн€€ лева€
    1.0f, 1.0f, 1.0f, // 4: передн€€ нижн€€ лева€
    1.0f, 1.0f, 1.0f, // 5: передн€€ нижн€€ права€
    1.0f, 1.0f, 1.0f, // 6: передн€€ верхн€€ права€
    1.0f, 1.0f, 1.0f, // 7: передн€€ верхн€€ лева€
};
unsigned int cube8vIndexes[] = {
    // «адн€€ грань (z = -0.5)
    0, 1, 2, 0, 2, 3,
    // ѕередн€€ грань (z = 0.5)
    4, 6, 5, 4, 7, 6,
    // Ћева€ грань (x = -0.5)
    4, 3, 0, 4, 7, 3,
    // ѕрава€ грань (x = 0.5)
    1, 6, 2, 1, 5, 6,
    // Ќижн€€ грань (y = -0.5)
    0, 5, 4, 0, 1, 5,
    // ¬ерхн€€ грань (y = 0.5)
    3, 6, 7, 3, 2, 6};

GLFWwindow *InitGLContext(const std::string &title, int wwidth, int wheight, std::string &errorLog) {
  if (!glfwInit()) {
    errorLog = "InitGLContext::Failed to initialize GLFW\n";
    return nullptr;
  };
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  GLFWwindow *window =
      glfwCreateWindow(wwidth, wheight, title.c_str(), nullptr, nullptr);
  if (window == nullptr) {
    errorLog = "InitGLContext::Failed to create GLFW window\n";
    glfwTerminate();
    return nullptr;
  }
  glfwMakeContextCurrent(window);

  // «агрузка расширений OpenGL - позвол€ет использовать методы OpenGL
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    errorLog = "InitGLContext::Failed to initialize GLAD\n";
    glfwTerminate();
    return nullptr;
  }
  return window;
}


int main() {
  const std::string vertShaderPath = "C:/Users/tyule/source/repos/GUI_Windows_Apps/3D Viewport application/resources/shaders/BaseVertShader.vert", fragShaderPath = "C:/Users/tyule/source/repos/GUI_Windows_Apps/3D Viewport application/resources/shaders/BaseFragShader.frag";

  struct WndGeometry {
    int width;
    int height;
  };

  struct Vertex {
    glm::vec3 position;
    glm::vec3 color;
  };
  const Vertex triangle[3] = {{{-0.6f, -0.4f, 0.0f}, {1.0f, 0.0f, 0.0f}},
                              {{0.6f, -0.4f, 0.0f}, {0.0f, 1.0f, 0.0f}},
                              {{0.0f, 0.6f, 0.0f}, {0.0f, 0.0f, 1.0f}}};

  std::string errorLog;
  GLFWwindow *window;
  std::string wndTitle = "Viewport";

  WndGeometry wndGeometry;
  wndGeometry.height = 800;
  wndGeometry.width = 800;

  window = InitGLContext(wndTitle, wndGeometry.height, wndGeometry.width, errorLog);
  if (window == nullptr) {
    printf("%s \n", errorLog.c_str());
    glfwTerminate();
    return -1;
  };

  try {
    ShaderProgram baseProgram = {vertShaderPath, fragShaderPath};
    GLuint baseProgramHandle = baseProgram.getProgramHandle();

    GLuint VBO[2];
    GLuint VAO;
    GLuint EBO;
    GLuint UBO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(sizeof(VBO) / sizeof(VBO[0]), VBO);
    glGenBuffers(1, &EBO);
    glGenBuffers(1, &UBO);

    GLuint posHandle = VBO[0];
    GLuint colHandle = VBO[1];

    glBindBuffer(GL_ARRAY_BUFFER, posHandle);
    glBufferData(GL_ARRAY_BUFFER, 24 * sizeof(float), cube8v_pos, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, colHandle);
    glBufferData(GL_ARRAY_BUFFER, 24 * sizeof(float), cube8v_col, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 36 * sizeof(unsigned int), cube8vIndexes, GL_STATIC_DRAW);

    glBindVertexBuffer(0, posHandle, 0, sizeof(GL_FLOAT) * 3);
    glBindVertexBuffer(1, colHandle, 0, sizeof(GL_FLOAT) * 3);

    glVertexAttribFormat(0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexAttribBinding(0, 0);
    glVertexAttribFormat(1, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexAttribBinding(1, 1);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    auto model = glm::mat4(1.0f);
    model = glm::rotate(model, glm::radians(60.0f), glm::vec3(0.5f, 1.0f, 0.0f));

    auto modelLoc = glGetUniformLocation(baseProgramHandle, "model");

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glEnable(GL_DEPTH);
      // ќсновной цикл
      while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        baseProgram.UseProgram();

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        glBindVertexArray(VAO);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
      }

      glfwDestroyWindow(window);
      glfwTerminate();
      return 0;

  } catch (GLProgramException &ex) {
    std::cerr << ex.what();
  }
}