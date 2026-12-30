
#include "Hooks/Hooks.hpp"
#include "Settings/Settings.hpp"

static void ReportAndFail(const std::string reason) {
    REX::FAIL(
        fmt::format("{} Failed to initialize - {}. Check the log at {}/{}.log for more information.",
            Plugin::NAME,
            reason,
            "Documents/My Games/Skyrim Special Edition/SKSE",
            Plugin::NAME
        )
    );
}

static void MessageEventCallback(SKSE::MessagingInterface::Message* a_msg)
{
	switch (a_msg->type) {
	case SKSE::MessagingInterface::kDataLoaded:
		break;
	default:
		break;
	}
}

extern "C" DLLEXPORT constinit auto SKSEPlugin_Version = []()
{
    SKSE::PluginVersionData v{};

    v.PluginVersion(Plugin::VERSION);
    v.PluginName(Plugin::NAME);
    v.AuthorName("SeaSparrow"sv);
    v.UsesAddressLibrary();
    v.UsesUpdatedStructs();

    return v;
}();

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse) {
	SKSE::InitInfo info;
	info.log = true;
	info.hook = Hooks::PLUGIN_HOOKS;
	info.trampoline = Hooks::PLUGIN_USES_TRAMPOLINE;
	info.trampolineSize = Hooks::ALLOC_SIZE;

	SKSE::Init(a_skse, info);
	REX::INFO("Author: SeaSparrow"sv);

	const auto ver = a_skse->RuntimeVersion();

#ifdef SKYRIM_GOG
	static constexpr std::array<REL::Version, 4> supported = 
	{
		SKSE::RUNTIME_SSE_1_6_1130,
		SKSE::RUNTIME_SSE_1_6_1170,
		SKSE::RUNTIME_SSE_1_6_1179,
		REL::Version(1, 6, 1179, 1) // no idea what this is still
	};
#else
	static constexpr std::array<REL::Version, 2> supported = 
	{
		SKSE::RUNTIME_SSE_1_7_104,
		SKSE::RUNTIME_SSE_1_7_99
	};	
#endif

	if ((ver < SKSE::RUNTIME_SSE_LATEST) && (!std::ranges::contains(supported, ver))) {
		REX::CRITICAL("Game Version: {}"sv, ver.string());
		REX::CRITICAL("Supported Versions:"sv);
		for (const auto& allowed : supported) {
			REX::CRITICAL("  - {}"sv, allowed.string());
		}
		REX::FAIL(
			fmt::format(
				"You are using a version not supported by this plugin. Check the log at (Documents/My Games/Skyrim Special Edition/{}.log for more information."sv, 
				Plugin::NAME
			)
		);
	}

	SECTION_SEPARATOR;
	if (!Settings::Initialize()) {
		ReportAndFail("Failed to read INI settings");
	}
	SECTION_SEPARATOR;
	if (!Hooks::Install()) {
		ReportAndFail("Failed to install hooks");
	}
	SECTION_SEPARATOR;

	const auto messaging = SKSE::GetMessagingInterface();
	messaging->RegisterListener(&MessageEventCallback);

	return true;
}