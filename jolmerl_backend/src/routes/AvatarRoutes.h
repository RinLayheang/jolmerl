#pragma once

#include <crow.h>
#include <string>

// The picture of a user: a cute animal made from the username.
// The same name always gives the same picture, so no upload is needed.
std::string avatarSvg(const std::string& username);

void registerAvatarRoutes(crow::SimpleApp& app);
