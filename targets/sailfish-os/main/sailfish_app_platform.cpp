/* targets/sailfish-os/main/sailfish_app_platform.cpp
 * The GeaOS process model for Sailfish OS: a Home build runs installed apps
 * as their own processes (and hides while one is on screen), an app started
 * by a Home answers to it, anything else runs alone (geaos_process.h,
 * processPlatform). */
#include "geaos_process.h"

extern "C" void sailfish_display_set_visible(bool visible);

namespace gea::sailfish {

namespace {

const char *targetKey()
{
#if defined(__aarch64__)
	return "linux-arm64";
#elif defined(__x86_64__)
	return "linux-x64";
#elif defined(__arm__)
	return "linux-arm";
#else
	return "linux";
#endif
}

bool g_hidden = false;

}  // namespace

void installAppLauncherPlatform(const char *currentAppId)
{
	gea::geaos::processPlatform::install({currentAppId ? currentAppId : "", targetKey(), "", ""});
}

// Once per loop turn. True while this shell should not draw: Home with an
// app on screen.
bool tickAppLauncherPlatform(bool frameShown)
{
	using namespace gea::geaos;
	processPlatform::tick(frameShown);
	const bool covered = processPlatform::covered();
	if (covered != g_hidden) {
		g_hidden = covered;
		sailfish_display_set_visible(!covered);
	}
	return covered;
}

bool appLauncherPlatformWantsQuit() { return gea::geaos::processPlatform::quitRequested(); }

}  // namespace gea::sailfish
