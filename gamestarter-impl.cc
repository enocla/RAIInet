module gamestarter;
import <fstream>;
import <random>;
import <algorithm>;
import <stdexcept>;
import <chrono>;
import <optional>;
import abilityfactory;

const std::vector<std::string> allLinks = {"D1", "D2", "D3", "D4",
                                           "V1", "V2", "V3", "V4"};

std::vector<Piece> makeLinks(PlayerId owner,
                             const std::vector<std::string> &tokens) {
  auto sorted = tokens;
  std::ranges::sort(sorted);
  if (sorted != allLinks)
    throw std::invalid_argument{"links must be D1-D4 and V1-V4"};

  std::vector<Piece> links;
  for (int i = 0; i < LINKS_PER_PLAYER; i++) {
    auto type = tokens[i][0] == 'V' ? PieceType::Virus : PieceType::Data;
    links.emplace_back(PieceId::of(owner, i), owner, type,
                       (int)(tokens[i][1] - '0'));
  }
  return links;
}

std::vector<Piece> readPlacement(const std::string &filename, PlayerId owner) {
  std::ifstream file{filename};
  if (!file)
    throw std::invalid_argument{"can't open " + filename};

  std::vector<std::string> tokens;
  for (std::string t; file >> t;)
    tokens.push_back(t);
  return makeLinks(owner, tokens);
}

std::vector<Piece> randomPlacement(PlayerId owner) {
  auto tokens = allLinks;
  unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
  std::default_random_engine rng{seed};
  std::ranges::shuffle(tokens, rng);
  return makeLinks(owner, tokens);
}

// the player number p in a flag like "-link<p>", no value if it isn't one
std::optional<int> playerFlag(const std::string &flag,
                              const std::string &prefix) {
  if (flag.size() != prefix.size() + 1 || !flag.starts_with(prefix))
    return std::nullopt;
  int p = flag.back() - '0';
  if (p < 1 || p > PLAYER_COUNT)
    return std::nullopt;
  return p;
}

StartOptions parseArgs(int argc, char *argv[]) {
  // player p's at index p - 1, empty link file means random
  std::vector<std::string> linkFiles(PLAYER_COUNT);
  std::vector<std::string> abilityOrders(PLAYER_COUNT, "LFDSP");
  StartOptions options;

  for (int i = 1; i < argc; i++) {
    std::string flag = argv[i];
    if (flag == "-graphics") {
      options.graphics = GraphicsOptions::OneDisplay;
      continue;
    }

    if (flag == "-graphicstwo") {
      options.graphics = GraphicsOptions::Duel;
      continue;
    }

    if (i + 1 >= argc)
      throw std::invalid_argument{flag + " was passed without argument"};

    std::string value = argv[++i];
    if (auto p = playerFlag(flag, "-link"))
      linkFiles.at(*p - 1) = value;
    else if (auto p = playerFlag(flag, "-ability"))
      abilityOrders.at(*p - 1) = value;
    else
      throw std::invalid_argument{"unknown option " + flag};
  }

  auto &g = options.game;
  for (int p = 1; p <= PLAYER_COUNT; ++p) {
    const std::string &file = linkFiles.at(p - 1);
    for (auto &link : file.empty() ? randomPlacement(PlayerId{p})
                                   : readPlacement(file, PlayerId{p}))
      g.links.push_back(std::move(link));
    g.abilities.push_back(makeAbilities(abilityOrders.at(p - 1), PlayerId{p}));
  }
  return options;
}
