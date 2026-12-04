// taken from 1269 graphicsdemo
module;
#include <X11/Xlib.h>
export module xwindow;
import <iostream>;
import <string>;

export class Xwindow {
  Display *d;
  Window w;
  int s;
  GC gc;
  unsigned long colours[11]; // one per colour in the enum below

  // do not copy
  Xwindow(const Xwindow &);
  Xwindow &operator=(const Xwindow &);

public:
  // x and y are where the window opens on the screen
  Xwindow(int width = 800, int height = 1200, int x = 10,
          int y = 10); // Constructor; displays the window.
  ~Xwindow();          // Destructor; destroys the window.

  // Available colours.
  enum {
    White = 0,
    Black,
    Red,
    Green,
    Blue,
    Cyan,
    Yellow,
    Magenta,
    Orange,
    Brown,
    OffWhite,
  };

  // Draws a rectangle
  void fillRectangle(int x, int y, int width, int height, int colour = Black);
  void rectangleWithBorders(int x, int y, int width, int height,
                            int fill = White, int borderColor = Black,
                            int borderWidth = 8);
  void drawBorder(int x, int y, int width, int height, int colour = Black,
                  int borderWidth = 8);

  // Draws a string
  void drawString(int x, int y, std::string msg);
};
