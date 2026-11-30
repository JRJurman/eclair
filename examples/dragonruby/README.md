# DragonRuby

This example is a simple DragonRuby program that validates the different behaviors of eclair in a DragonRuby game.

# Dependencies

This depends on c-extension support (available in the Indie and Pro tiers of DragonRuby).

# Instructions

1. Copy files to the `/mygame/` directory, keeping the directory structure (app, app-native).
2. Copy all the files from this project's `src` folder into `/mygame/app-native/eclair`.
3. Run the build script (`./app-native/build-macos.sh`, `./app-native/build-web.sh`, etc) from the `/mygame` directory.
4. Kick off the application / web build

### Windows

For windows build, you'll want to include this dll in your app-native folder:
- `nvdaControllerClient.dll` - https://download.nvaccess.org/releases/stable/
