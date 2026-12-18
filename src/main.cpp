#include "GameLauncher.h"
#include "GameModeNames.h"


int main(int argc, char* argv[]) {
    GameLauncher launcher;

    if (argc > 1) {
        return launcher.launch(argv[1]);
    } else {
        return launcher.launch(GameModeNames::kRandom);
    }
}