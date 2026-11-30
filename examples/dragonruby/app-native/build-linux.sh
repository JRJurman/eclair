# run from inside mygame folder
mkdir -p native/linux-amd64

clang -shared -fPIC -fvisibility=hidden -std=gnu99 -O2 -Wall \
	-isystem ../include -I app-native \
	app-native/eclair_bindings.c \
	app-native/eclair/eclair.c \
	app-native/eclair/eclair_linux.c \
	-ldl -lm \
	-o native/linux-amd64/eclair.so