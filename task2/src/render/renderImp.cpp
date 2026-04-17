module;

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

module AutoLayout.Render;

import AutoLayout.Camera;
import AutoLayout.NodeDraw;
import AutoLayout.Node;
import AutoLayout.EdgeDraw;
import AutoLayout.Graph;

namespace autol {
SFMLRender::SFMLRender(unsigned int width, unsigned int height)
    : width_(width), height_(height) {
  if (!font_.openFromFile(cFontPath_)) {
    throw std::runtime_error(std::string("Failed to load font from: ") +
                             std::string(cFontPath_));
  }
}

void SFMLRender::drawBackground(sf::RenderTarget& target, float viewWidth,
                                float viewHeight) const {
  sf::Vector2f viewCenter;
  if (auto* window = dynamic_cast<sf::RenderWindow*>(&target)) {
    viewCenter = window->getView().getCenter();
  } else {
    viewCenter = {viewWidth / 2.0f, viewHeight / 2.0f};
  }

  sf::RectangleShape bg(sf::Vector2f(viewWidth * 4.0f, viewHeight * 4.0f));
  bg.setOrigin({viewWidth * 2.0f, viewHeight * 2.0f});
  bg.setPosition(viewCenter);
  bg.setFillColor(sf::Color(25, 25, 35));
  target.draw(bg);

  sf::Color gridColor(40, 40, 55);
  float step = 50.0f;

  float left = viewCenter.x - viewWidth * 2.0f;
  float right = viewCenter.x + viewWidth * 2.0f;
  float top = viewCenter.y - viewHeight * 2.0f;
  float bottom = viewCenter.y + viewHeight * 2.0f;

  float startX = std::floor(left / step) * step;
  float startY = std::floor(top / step) * step;

  for (float x = startX; x <= right; x += step) {
    sf::Vertex line[] = {sf::Vertex(sf::Vector2f(x, top), gridColor),
                         sf::Vertex(sf::Vector2f(x, bottom), gridColor)};
    target.draw(line, 2, sf::PrimitiveType::Lines);
  }
  for (float y = startY; y <= bottom; y += step) {
    sf::Vertex line[] = {sf::Vertex(sf::Vector2f(left, y), gridColor),
                         sf::Vertex(sf::Vector2f(right, y), gridColor)};
    target.draw(line, 2, sf::PrimitiveType::Lines);
  }
}

void SFMLRender::drawNodes(sf::RenderTarget& target, const Graph& graph,
                           NodeInfoList& nodeMap) const {
  for (const auto& node : graph.getNodes()) {
    NodeDrawable drawable(node, font_);
    target.draw(drawable);
    nodeMap[node.getID()] = {drawable.getCenter(), drawable.getBounds()};
  }
}

void SFMLRender::drawEdges(sf::RenderTarget& target, const Graph& graph,
                           const NodeInfoList& nodeMap) const {
  for (const auto& edge : graph.getEdges()) {
    auto fromIt = nodeMap.find(edge.getFromID());
    auto toIt = nodeMap.find(edge.getToID());
    if (fromIt == nodeMap.end() || toIt == nodeMap.end()) continue;

    EdgeDrawable drawable(fromIt->second.center, toIt->second.center,
                          fromIt->second.bounds, toIt->second.bounds);
    target.draw(drawable);
  }
}

void SFMLRender::drawScene(sf::RenderTarget& target, const Graph& graph) const {
  drawBackground(target, static_cast<float>(width_),
                 static_cast<float>(height_));

  std::unordered_map<int, NodeInfo> nodeMap;
  nodeMap.reserve(graph.nodeCount());
  drawNodes(target, graph, nodeMap);
  drawEdges(target, graph, nodeMap);
}

void SFMLRender::drawHUD(sf::RenderTarget& target, const Camera& camera) const {
  sf::View hudView = target.getDefaultView();
  target.setView(hudView);

  sf::RectangleShape hudBg(sf::Vector2f(280.0f, 120.0f));
  hudBg.setPosition({10.0f, 10.0f});
  hudBg.setFillColor(sf::Color(15, 15, 25, 200));
  hudBg.setOutlineColor(sf::Color(60, 80, 130, 180));
  hudBg.setOutlineThickness(1.0f);
  target.draw(hudBg);

  sf::Text title(font_);
  title.setString("Visual Graph Engine");
  title.setCharacterSize(16);
  title.setFillColor(sf::Color(130, 160, 220));
  title.setPosition({20.0f, 18.0f});
  target.draw(title);

  std::ostringstream oss;
  oss << std::fixed << std::setprecision(0)
      << "Zoom: " << (camera.getZoomLevel() * 100.0f) << "%";

  sf::Text zoomText(font_);
  zoomText.setString(oss.str());
  zoomText.setCharacterSize(13);
  zoomText.setFillColor(sf::Color(160, 170, 200));
  zoomText.setPosition({20.0f, 44.0f});
  target.draw(zoomText);

  sf::Text controls(font_);
  controls.setString(
      "Scroll: zoom | Drag: pan\nR: reset | S: screenshot | Esc: quit");
  controls.setCharacterSize(12);
  controls.setFillColor(sf::Color(110, 120, 150));
  controls.setPosition({20.0f, 68.0f});
  target.draw(controls);
}

void SFMLRender::handleEvents(sf::RenderWindow& window, Camera& camera,
                              bool& running) {
  static bool dragging = false;
  static sf::Vector2i lastMouse;

  while (const auto event = window.pollEvent()) {
    if (event->is<sf::Event::Closed>()) {
      window.close();
    } else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
      if (keyPressed->code == sf::Keyboard::Key::Escape) {
        window.close();
      } else if (keyPressed->code == sf::Keyboard::Key::R) {
        camera.reset(static_cast<float>(width_), static_cast<float>(height_));
      } else if (keyPressed->code == sf::Keyboard::Key::S) {
        sf::Texture tex;
        if (!tex.resize(window.getSize())) {
          std::cerr << "Failed to resize screenshot texture\n";
          continue;
        }
        tex.update(window);
        sf::Image img = tex.copyToImage();
        if (img.saveToFile("screenshot.png")) {
          std::cout << "Screenshot saved to screenshot.png\n";
        }
      }
    } else if (const auto* scroll =
                   event->getIf<sf::Event::MouseWheelScrolled>()) {
      sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
      sf::Vector2f worldPos =
          window.mapPixelToCoords(mousePixel, camera.getView());
      float zoomFactor = (scroll->delta > 0) ? cZoomStep_ : (1.0f / cZoomStep_);
      camera.zoom(zoomFactor, worldPos);
    } else if (const auto* btnPressed =
                   event->getIf<sf::Event::MouseButtonPressed>()) {
      if (btnPressed->button == sf::Mouse::Button::Left ||
          btnPressed->button == sf::Mouse::Button::Middle) {
        dragging = true;
        lastMouse = sf::Mouse::getPosition(window);
      }
    } else if (const auto* btnReleased =
                   event->getIf<sf::Event::MouseButtonReleased>()) {
      if (btnReleased->button == sf::Mouse::Button::Left ||
          btnReleased->button == sf::Mouse::Button::Middle) {
        dragging = false;
      }
    } else if (event->is<sf::Event::MouseMoved>()) {
      if (dragging) {
        sf::Vector2i current = sf::Mouse::getPosition(window);
        sf::Vector2i delta = current - lastMouse;
        camera.pan(static_cast<float>(delta.x), static_cast<float>(delta.y));
        lastMouse = current;
      }
    } else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
      camera.reset(static_cast<float>(resized->size.x),
                   static_cast<float>(resized->size.y));
      width_ = resized->size.x;
      height_ = resized->size.y;
    }
  }
}

void SFMLRender::display(const Graph& graph) {
  sf::RenderWindow window(sf::VideoMode({width_, height_}),
                          "Visual Graph Engine");
  window.setFramerateLimit(60);

  Camera camera(static_cast<float>(width_), static_cast<float>(height_));
  bool running = true;

  while (running && window.isOpen()) {
    handleEvents(window, camera, running);

    window.setView(camera.getView());
    window.clear(sf::Color(25, 25, 35));

    drawScene(window, graph);
    drawHUD(window, camera);

    window.display();
  }

  window.close();
}

void SFMLRender::render(const Graph& graph) {
  sf::RenderTexture texture;
  if (!texture.resize({width_, height_})) {
    throw std::runtime_error("Failed to create render texture");
  }

  texture.clear(sf::Color(25, 25, 35));
  drawScene(texture, graph);
  texture.display();

  sf::Image image = texture.getTexture().copyToImage();
  if (!image.saveToFile(outputPath_.string())) {
    throw std::runtime_error("Failed to save image to: " +
                             outputPath_.string());
  }
}

void SFMLRender::setOutputPath(const std::filesystem::path& output) {
  outputPath_ = output;
}

}  // namespace autol
