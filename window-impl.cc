// taken from 1269 graphicsdemo
module;
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <unistd.h>
module xwindow;
import <iostream>;
import <cstdlib>;
import <string>;

using namespace std;

Xwindow::Xwindow(int width, int height, int x, int y) {

  d = XOpenDisplay(NULL);
  if (d == NULL) {
    cerr << "Cannot open display" << endl;
    exit(1);
  }
  s = DefaultScreen(d);
  w = XCreateSimpleWindow(d, RootWindow(d, s), x, y, width, height, 1,
                          BlackPixel(d, s), WhitePixel(d, s));
  XSelectInput(d, w, ExposureMask | KeyPressMask);
  XMapRaised(d, w);

  Pixmap pix =
      XCreatePixmap(d, w, width, height, DefaultDepth(d, DefaultScreen(d)));
  gc = XCreateGC(d, pix, 0, (XGCValues *)0);

  XFlush(d);
  XFlush(d);

  // Set up colours.
  XColor xcolour;
  Colormap cmap;
  const char *color_vals[11] = {
      "cornsilk1",      // White
      "gray20",         // Black
      "tomato1",        // Red
      "palegreen",      // Green
      "cornflowerblue", // Blue
      "paleturquoise",  // Cyan
      "khaki1",         // Yellow
      "plum",           // Magenta
      "sandybrown",     // Orange
      "rosybrown",      // Brown
      "cornsilk3",      // OffWhite
  };

  cmap = DefaultColormap(d, DefaultScreen(d));
  for (int i = 0; i < 11; ++i) {
    XParseColor(d, cmap, color_vals[i], &xcolour);
    XAllocColor(d, cmap, &xcolour);
    colours[i] = xcolour.pixel;
  }

  XSetWindowBackground(d, w, colours[White]);
  XClearWindow(d, w);

  XSetForeground(d, gc, colours[Black]);

  // Make window non-resizeable.
  XSizeHints hints;
  hints.flags = (USPosition | PSize | PMinSize | PMaxSize);
  hints.x = x; // USPosition says to use these, they were never set before
  hints.y = y;
  hints.height = hints.base_height = hints.min_height = hints.max_height =
      height;
  hints.width = hints.base_width = hints.min_width = hints.max_width = width;
  XSetNormalHints(d, w, &hints);

  XSynchronize(d, True);

  usleep(1000);
}

Xwindow::~Xwindow() {
  XFreeGC(d, gc);
  XCloseDisplay(d);
}

void Xwindow::fillRectangle(int x, int y, int width, int height, int colour) {
  XSetForeground(d, gc, colours[colour]);
  XFillRectangle(d, w, gc, x, y, width, height);
  XSetForeground(d, gc, colours[Black]);
}

void Xwindow::rectangleWithBorders(int x, int y, int width, int height,
                                   int fill, int borderColor, int borderWidth) {

  fillRectangle(x + borderWidth, y + borderWidth, width - 2 * borderWidth,
                height - 2 * borderWidth, fill);
  drawBorder(x, y, width, height, borderColor, borderWidth);
}

void Xwindow::drawBorder(int x, int y, int width, int height, int colour,
                         int borderWidth) {
  // left
  fillRectangle(x, y, borderWidth, height, colour);
  // right
  fillRectangle(x + width - borderWidth, y, borderWidth, height, colour);

  // top
  fillRectangle(x, y, width, borderWidth, colour);
  // bottom
  fillRectangle(x, y + height - borderWidth, width, borderWidth, colour);
}

void Xwindow::drawString(int x, int y, string msg) {
  XDrawString(d, w, DefaultGC(d, s), x, y, msg.c_str(), msg.length());
}
