export module graphics;

import <optional>;
import ids;
import game;
import view;
import xwindow;

export class GraphicsDisplay : public View {
  // hold state??
  Xwindow w;

public:
  explicit GraphicsDisplay(Game &game,
                           std::optional<PlayerId> viewpoint = PlayerId{1});
  void render() override;
};
