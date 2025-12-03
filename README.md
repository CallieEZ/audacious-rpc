# Audacious RPC

Discord Rich Presence support plugin for audacious.

Other projects have been made to do this but none had a config menu to customize applicationID or music info so I figured I'll poke at this.

# BUILD #

Requires audacious installed as a system package with libaudcore, setup build with
 ```sh
meson build
cd build
 ```
Then you can either compile with the following command and move the shared library libAudacious_RPC.so into your Audacious plugin directory (likely /lib64/audacious/General)

 ```sh
meson compile Audacious_RPC
 ```

Otherwise, after building, if you're on arch linux or are otherwise sure of the install location, you can install the library directly with 

 ```sh
meson install
 ```

# TODO #

- Windows support
- Flatpak functionality
- Album cover fetching