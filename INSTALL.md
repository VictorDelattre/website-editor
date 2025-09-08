# Installing Website Editor

## Linux
To launch the application, you must first install all its dependencies.
You can use the package manager of your choice.

Here are some commands to resolve these dependencies for Linux distributions based on Arch with [pacman](#pacman) and based on Debian via [apt](#advanced-packaging-tool-apt).

You can also research how to install these packages differently.

### Pacman
```console
# pacman -S make cmake qt5-base
```

### Advanced Packaging Tool (Apt)
```console
# apt install software-properties-common
# add-apt-repository ppa:george-edison55/cmake-3.x
# apt update
# apt install make cmake qt5-default
```

### Launch
To launch the application, navigate to its root directory and run these commands:
```console
$ bash ./scripts/launch_unix.sh
$ ./build/WebsiteEditor
```

## Windows
Website Editor isn't currently available for Windows.

## macOS
Website Editor isn't currently available for macOS.
