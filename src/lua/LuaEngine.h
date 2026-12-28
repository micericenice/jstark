#ifndef JSTARK_LUAENGINE_H
#define JSTARK_LUAENGINE_H

#include <string>
#include "../api/EditorAPI.h"

struct lua_State;

class LuaEngine {
public:
    explicit LuaEngine(EditorAPI& api);
    ~LuaEngine();

    std::string runString(const std::string& code);
    std::string runFile(const std::string& path);

private:
    lua_State* L = nullptr;
    EditorAPI& api;
    void registerAPI();
};


#endif //JSTARK_LUAENGINE_H