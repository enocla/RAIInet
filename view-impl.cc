module view;

View::View(Game &game, std::optional<PlayerId> viewpoint)
    : game{game}, viewpoint{viewpoint} {}

void View::notify(Event e) {
  if (e == Event::Changed) {
    render();
  } else if (e == Event::ShowAbilities) {
    showAbilities();
  }
}
