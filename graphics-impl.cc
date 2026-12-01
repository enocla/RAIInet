module graphics;
import xwindow;

import <string>;
import <iostream>;

using namespace std;

GraphicsDisplay::GraphicsDisplay(Game &game, std::optional<PlayerId> viewpoint)
    : View{game, viewpoint} {}

void GraphicsDisplay::render() {
  w.fillRectangle(100, 200, 50, 250, Xwindow::Blue);

  w.drawString(50, 50, "Hello!");

  char c;
  cin >> c;
}
