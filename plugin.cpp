#include <iostream>
#include <libaudcore/drct.h>
#include <libaudcore/hook.h>
#include <libaudcore/plugin.h>
#include <libaudcore/preferences.h>
#include <libaudcore/runtime.h>
#include <discord_rpc.h>
#include <ctime>
#include <thread>
#include <cstring>
#include <sstream>
#include <libaudcore/i18n.h>
#define EXPORT __attribute__((visibility("default")))

static DiscordEventHandlers* handlers;

class RPCPlugin : public GeneralPlugin
{
public:
    static const char about[];
    static const char * const defaults[];
    static const PreferencesWidget widgets[];
    static const PluginPreferences prefs;
    static constexpr PluginInfo info = {
        N_("Discord RPC"),
        N_("Audacious-RPC"),
        about,
        & prefs,
        PluginQtOnly
    };
    bool init();
    void cleanup();

    constexpr RPCPlugin () : GeneralPlugin (info, false) {}
private:
    static void update_presence(void* data, void* user);
    static void end_presence(void* data, void* user);

};

//unsure if this is needed for third party plugins, very little documentation for audacious plugins I could find
EXPORT RPCPlugin aud_plugin_instance;

const char* const RPCPlugin::defaults[] = {
    "show_name", "TRUE",
    "show_artist", "TRUE",
    "show_album", "TRUE",
    "applicationID", ""
};

const PreferencesWidget RPCPlugin::widgets[] = {
    WidgetLabel (N_("<b>Toggle RPC track info</b> (Takes effect on track change)")),
    WidgetCheck (N_("Show track name"),
        WidgetBool ("rpcplugin", "show_name")),
    WidgetCheck (N_("Show track artist"),
        WidgetBool ("rpcplugin", "show_artist")),
    WidgetCheck (N_("Show track album"),
        WidgetBool ("rpcplugin", "show_album")),
    WidgetLabel (N_("<b>Custom applicationID</b> (Requires restart)")),
    WidgetEntry (N_("applicationID"),
        WidgetString ("rpcplugin", "applicationID")),

};

const PluginPreferences RPCPlugin::prefs = {{widgets}};


bool RPCPlugin::init() {
    aud_config_set_defaults ("rpcplugin", defaults);
    handlers = new DiscordEventHandlers{};
    //clearing field won't default it so here's the workaround
    std::string id{aud_get_str("rpcplugin", "applicationID")};
    if (id.empty()) {
        id = "1392196183585198260";
    }
    Discord_Initialize(id.c_str(), handlers, 1, nullptr);
    //Wasn't able to find a definitive list of events, so if there's any redundant calls or scenarios where presence fails to change, file an issue
    hook_associate ("playback ready", update_presence, nullptr);
    hook_associate ("playback seek", update_presence, nullptr);
    hook_associate ("playback pause", end_presence, nullptr);
    hook_associate ("playback stop", end_presence, nullptr);
    hook_associate ("playback unpause", update_presence, nullptr);
    hook_associate ("title change", end_presence, nullptr);
    return true;
}

void RPCPlugin::cleanup() {
    Discord_ClearPresence();
    Discord_Shutdown();
    hook_dissociate ("playback ready", update_presence);
    hook_dissociate ("playback seek", update_presence);
    hook_dissociate ("playback pause", end_presence);
    hook_dissociate ("playback stop", end_presence);
    hook_dissociate ("playback unpause", update_presence);
    hook_dissociate ("title change", end_presence);
    delete handlers;
}

void RPCPlugin::update_presence(void* data, void* user) {
    end_presence(nullptr, nullptr);
    //failsafe because playback ready emits on startup with a paused song, causing RPC to go off when it shouldn't
    //hooking into the playback start event fails to emit song metadata for whatever reason
    if (aud_drct_get_paused()) {
        return;
    }
    const Tuple tuple = aud_drct_get_tuple();

    DiscordRichPresence presence{};
    std::string title{};
    if (tuple.get_str(Tuple::Title)) {
        title = tuple.get_str(Tuple::Title);
    }
    if (!title.empty()) {
        if (!aud_get_bool("rpcplugin", "show_name")) {
            title = "Title Hidden";
        }
        presence.details = title.c_str();
    } else {
        title = "No Title Found";
        presence.details = title.c_str();
    }

    std::stringstream info{};
    std::string infostr{};
    if (tuple.get_str(Tuple::Artist) && aud_get_bool("rpcplugin", "show_artist")) {
        const std::string artist{tuple.get_str(Tuple::Artist)};
        info << artist << " \u2014 ";
    }
    if (tuple.get_str(Tuple::Album)&& aud_get_bool("rpcplugin", "show_album")) {
        const std::string album{tuple.get_str(Tuple::Album)};
        info << album;
    }
    if ((tuple.get_str(Tuple::Artist)&& aud_get_bool("rpcplugin", "show_artist")) || (tuple.get_str(Tuple::Album) && aud_get_bool("rpcplugin", "show_album"))) {
        infostr = info.str();
        presence.state = infostr.c_str();
    }
    presence.startTimestamp = time(nullptr) - (aud_drct_get_time()/1000);
    presence.endTimestamp = time(nullptr) - (aud_drct_get_time()/1000) + (aud_drct_get_length()/1000);
    Discord_UpdatePresence(&presence);
}

void RPCPlugin::end_presence(void* data, void* user) {
    Discord_ClearPresence();
}

const char RPCPlugin::about[] = N_("A plugin for showing the active track and associated info as a discord rich presence status.");