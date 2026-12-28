#include "LuaEngine.h"
#include "../os/Platform.h"
#include <lua.hpp>

static EditorAPI* g_api = nullptr;

static int l_insert(lua_State* L) {
    const char* str = luaL_checkstring(L, 1);
    if (g_api) g_api->insert(str);
    return 0;
}

static int l_notify(lua_State* L) {
    const char* msg = luaL_checkstring(L, 1);
    if (g_api) g_api->notify(msg);
    return 0;
}

static int l_os(lua_State* L) {
    lua_pushstring(L, Platform::getOSName().c_str());
    return 1;
}

static int l_lines(lua_State* L) {
    lua_pushinteger(L, g_api ? g_api->lineCount() : 0);
    return 1;
}

LuaEngine::LuaEngine(EditorAPI& api) : api(api) {
    g_api = &api;
    L = luaL_newstate();
    luaL_openlibs(L);
    registerAPI();
}

LuaEngine::~LuaEngine() {
    if (L) lua_close(L);
}

void LuaEngine::registerAPI() {
    lua_newtable(L);

    lua_pushcfunction(L, l_insert);
    lua_setfield(L, -2, "insert");

    lua_pushcfunction(L, l_notify);
    lua_setfield(L, -2, "notify");

    lua_pushcfunction(L, l_os);
    lua_setfield(L, -2, "os");

    lua_pushcfunction(L, l_lines);
    lua_setfield(L, -2, "lines");

    lua_setglobal(L, "jstark");
}

std::string LuaEngine::runString(const std::string& code) {
    if (luaL_dostring(L, code.c_str()) != LUA_OK) {
        std::string err = lua_tostring(L, -1);
        lua_pop(L, 1);
        return "Lua Error: " + err;
    }
    return "Lua OK";
}

std::string LuaEngine::runFile(const std::string& path) {
    if (!Platform::fileExists(path)) return "No init.lua found";
    if (luaL_dofile(L, path.c_str()) != LUA_OK) {
        std::string err = lua_tostring(L, -1);
        lua_pop(L, 1);
        return "Lua Error: " + err;
    }
    return "Loaded " + path;
}