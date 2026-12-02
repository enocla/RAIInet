import <iostream>;
import <stdexcept>;
import <utility>;
import <memory>;
import <vector>;

import game;
import gamestarter;
import textdisplay;
import commandinterpreter;
import graphics;
import ids;

int main(int argc, char *argv[]) {
  try {
    StartOptions options = parseArgs(argc, argv);

    Game game{std::move(options.game)};

    TextDisplay text{game};
    game.attach(&text);

    std::vector<std::unique_ptr<GraphicsDisplay>> displays;

    if (options.graphics == GraphicsOptions::OneDisplay) {
      displays.push_back(std::make_unique<GraphicsDisplay>(game));
      game.attach(&*displays.at(0));
    } else if (options.graphics == GraphicsOptions::Duel) {
      // one window per player, from their point of view
      for (int p = 1; p <= PLAYER_COUNT; ++p) {
        displays.push_back(
            std::make_unique<GraphicsDisplay>(game, PlayerId{p}));
        game.attach(&*displays.back());
      }
    }

    CommandInterpreter interpreter{game};

    game.notifyObservers();
    interpreter.run(std::cin);

    if (game.getWinner())
      std::cout << "Player " << game.getWinner()->value << " wins!\n";
  } catch (std::invalid_argument &e) {
    std::cerr << "error: " << e.what() << '\n';
    return 1;
  } catch (std::exception &e) {
    std::cerr << "internal error: " << e.what() << '\n';
    return 1;
  }
}
