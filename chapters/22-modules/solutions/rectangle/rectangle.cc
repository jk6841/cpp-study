export module rectangle;

export struct Rectangle {
  int width;
  int height;
};

export int AreaPlusPerimeter(const Rectangle& rectangle) {
  return rectangle.width * rectangle.height +
         2 * (rectangle.width + rectangle.height);
}
