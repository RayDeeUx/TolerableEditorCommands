#pragma once

#include <Geode/Geode.hpp>

/*
Welcome to the TolerableEditorCommands API!

The process is pretty simple.

AddEditorCommandEvent:
  - state your name (what the button should be labeled), and
  - reason for business (what the button should do when pressed).
  - try to keep it within 25 or 50 characters, please.
    (if you *REALLY* need more than 25 or 50 chars, it will be displayed as a marquee instead)
	(>25 characters will trigger a marquee for the command button in the custom editor tab)
	(>50 characters will trigger a marquee for the command button in the editor commands popup)

	Example:

	(void) TolerableEditorCommands::API::addEditorCommand(
		"print-hello-world"_spr,
		"Print Hello World!",
		[](EditorUI* editorUI, CCMenuItemSpriteExtra* sender) {
			Notification::create(fmt::format("Hello world! sender != nullptr: {}\nCurrently Editing: {}", sender != nullptr, editorUI && editorUI->m_editorLayer && editorUI->m_editorLayer->m_level ? editorUI->m_editorLayer->m_level->m_levelName : "Unknown Level"))->show();
		}
	);

	(void) TolerableEditorCommands::API::addEditorCommand(
		"rickroll"_spr,
		"Rickroll Copypasta + Notification",
		[](EditorUI* editorUI, CCMenuItemSpriteExtra* sender) {
			Notification* notif = Notification::create("We're no strangers to love\nYou know the rules and so do I\nA full commitment's what I'm thinking of\nYou wouldn't get this from any other guy\n\nI just wanna tell you how I'm feeling\nGotta make you understand\n\nNever gonna give you up\nNever gonna let you down\nNever gonna run around and desert you\nNever gonna make you cry\nNever gonna say goodbye\nNever gonna tell a lie and hurt you\n\nWe've known each other for so long\nYour heart's been aching, but you're too shy to say it\nInside, we both know what's been going on\nWe know the game and we're gonna play it\n\nAnd if you ask me how I'm feeling\nDon't tell me you're too blind to see\n\nNever gonna give you up\nNever gonna let you down\nNever gonna run around and desert you\nNever gonna make you cry\nNever gonna say goodbye\nNever gonna tell a lie and hurt you\n\nNever gonna give you up\nNever gonna let you down\nNever gonna run around and desert you\nNever gonna make you cry\nNever gonna say goodbye\nNever gonna tell a lie and hurt you\n\n(Ooh, give you up)\n(Ooh, give you up)\nNever gonna give, never gonna give\n(Give you up)\nNever gonna give, never gonna give\n(Give you up)\n\nWe've known each other for so long\nYour heart's been aching, but you're too shy to say it\nInside, we both know what's been going on\nWe know the game and we're gonna play it\n\nI just wanna tell you how I'm feeling\nGotta make you understand\n\nNever gonna give you up\nNever gonna let you down\nNever gonna run around and desert you\nNever gonna make you cry\nNever gonna say goodbye\nNever gonna tell a lie and hurt you\n\nNever gonna give you up\nNever gonna let you down\nNever gonna run around and desert you\nNever gonna make you cry\nNever gonna say goodbye\nNever gonna tell a lie and hurt you\n\nNever gonna give you up\nNever gonna let you down\nNever gonna run around and desert you\nNever gonna make you cry\nNever gonna say goodbye\nNever gonna tell a lie and hurt you");
			notif->setScale(.25f);
			notif->show();
		}
	);

AddEditorCommandWithSpriteEvent:
  - like AddEditorCommandEvent, but with an extra CCSprite for extra flair.
  - if you're gonna pass in a nullptr as the CCSprite then don't bother.
    just go back to using AddEditorCommandEvent smh. otherwise...
  - !!! DO NOT SMUGGLE CHILDREN NODES INTO THE CCSPRITE !!!
  - !!! JUST. DON'T. !!!
  - the EARLIEST POSSIBLE MOMENT you can run these commands is inside the $on_game(Loaded) macro.
    (arguably, you *can* use $on_game(ModsLoaded), but that'd be splitting hairs.)
    (the $on_game(TexturesLoaded) *technically* works, but can be fired multiple times per GD session. would not recommend.)

	Example:

	auto fooBarPrint = TolerableEditorCommands::API::addEditorCommandWithSprite(
		"print-hello-world-with-sprite"_spr,
		"Print Hello World! (w/sprite!)",
		[](EditorUI* editorUI, CCMenuItemSpriteExtra* sender) {
			Notification::create(fmt::format("Hello world! sender != nullptr: {}\nCurrently Editing: {}", sender != nullptr, editorUI && typeinfo_cast<LevelEditorLayer*>(editorUI->getParent()) ? LevelEditorLayer::get()->m_level->m_levelName : "Unknown Level"))->show();
		},
		geode::Ref(CCSprite::createWithSpriteFrameName("diffIcon_auto_btn_001.png"))
	);
	if (fooBarPrint.isErr()) {
		log::error("Adding fooBarPrint failed!!!! Double-check the CCSprite pointer!!!!");
	}

	A slightly more advanced example using geode::LazySprite instead of CCSprite:
	(don't worry about what size you use for the LazySprite, the API will sort that out for you)

	geode::LazySprite* foo = geode::LazySprite::create({40.f, 40.f}, false);
	foo->loadFromUrl("https://taskmaster.tv/apple-touch-icon.png");
	geode::Ref<CCSprite> bar = foo;
	auto fooBarTaskmaster = TolerableEditorCommands::API::addEditorCommandWithSprite(
		"taskmaster-with-sprite"_spr,
		"Taskmaster (UK) [the Original] {Channel 4 / Dave} (w/sprite!)",
		[](EditorUI* editorUI, CCMenuItemSpriteExtra* sender) {
			Notification * notif = Notification::create(fmt::format("Level Build Stats, First Open: {}\n\nTaskmaster is a British comedy panel game show created by comedian Alex Horne.\nIt is presented by Greg Davies, as the Taskmaster, and Horne, as the Taskmaster's assistant.\nIn each series of the programme, a group of five celebrities (mainly comedians) attempt to complete a series of challenges, referred to as \"tasks\".\nThe Taskmaster then reviews the contestants' attempts and awards points based on\nperformance, interpretation or other arbitrary, comedic factors.\nThese points determine the winner of each episode and, cumulatively, the series overall.", asp::time::SystemTime::fromUnix(editorUI->m_editorLayer->m_buildStats.m_firstOpen).toString()));
			notif->setScale(.25f);
			notif->show();
		},
		bar
	);
	if (fooBarTaskmaster.isErr()) {
		log::error("Adding fooBarTaskmaster failed!!!! Double-check the CCSprite pointer!!!!");
	}

Buttons added into the Editor Commands menu through this API
will be assigned node IDs as if YOU added them yourself!

...which is why you're required to supply one yourself.
MAKE SURE TO KEEP THEM UNIQUE WITH THE _SPR OPERATOR!!!
(YES, THIS OPERATOR RULE ***__WILL__*** BE ENFORCED!!!)

THAT BEING SAID, you're more than welcome to manipulate the button itself (among other things)
by listening to the EditorCommandAddedEvent and EditorCommandWithSpriteAddedEvent events
and making necessary changes to the button from there (with button's node children included!)

!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
Anyone who adds a custom sprite to their custom EditorCommandPopup buttons using this mod's API
===== SHOULD LISTEN TO ***__BOTH__*** EVENT CLASSES. ***__THIS IS NOT UP FOR DEBATE.__*** =====
users can disable sprites for all buttons (including sprites for buttons sent through this API)
!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

Examples:

TolerableEditorCommands::API::EditorCommandWithSpriteAddedEvent().listen([](const geode::Ref<CCMenuItemSpriteExtra>& button, const geode::Ref<CCSprite>& sprite, const std::string& name) {
	if (!button || !sprite || name.empty()) {
		log::error("[EditorCommandWithSpriteAddedEvent] SOMETHING WENT TERRIBLY WRONG");
	}
	log::info("[EditorCommandWithSpriteAddedEvent] button->getID(): {}", button->getID());
	log::info("[EditorCommandWithSpriteAddedEvent] button->getTag(): {}", button->getTag());
	log::info("[EditorCommandWithSpriteAddedEvent] sprite->getID(): {}", sprite->getID());
	log::info("[EditorCommandWithSpriteAddedEvent] sprite->getTag(): {}", sprite->getTag());
	log::info("[EditorCommandWithSpriteAddedEvent] name: {}", name);
}).leak();

TolerableEditorCommands::API::EditorCommandAddedEvent().listen([](const geode::Ref<CCMenuItemSpriteExtra>& button, const std::string& name) {
	if (!button || name.empty()) {
		log::error("[EditorCommandAddedEvent] SOMETHING WENT TERRIBLY WRONG");
	}
	log::info("[EditorCommandAddedEvent] button->getID(): {}", button->getID());
	log::info("[EditorCommandAddedEvent] button->getTag(): {}", button->getTag());
	log::info("[EditorCommandAddedEvent] name: {}", name);
}).leak();

The exact same principles apply with the EditorCommandAddedToCustomEditorTabEvent
and EditorCommandWithSpriteAddedToCustomEditorTabEvent classes:

TolerableEditorCommands::API::EditorCommandAddedToCustomEditorTabEvent().listen([](const geode::Ref<CCMenuItemSpriteExtra>& button, const std::string& name) {
	if (!button || name.empty()) {
		log::error("[EditorCommandAddedToCustomEditorTabEvent] SOMETHING WENT TERRIBLY WRONG");
	}
	log::info("[EditorCommandAddedToCustomEditorTabEvent] button->getID(): {}", button->getID());
	log::info("[EditorCommandAddedToCustomEditorTabEvent] button->getTag(): {}", button->getTag());
	log::info("[EditorCommandAddedToCustomEditorTabEvent] name: {}", name);
}).leak();

TolerableEditorCommands::API::EditorCommandWithSpriteAddedToCustomEditorTabEvent().listen([](const geode::Ref<CCMenuItemSpriteExtra>& button, const geode::Ref<CCSprite>& sprite, const std::string& name) {
	if (!button || !sprite || name.empty()) {
		log::error("[EditorCommandWithSpriteAddedToCustomEditorTabEvent] SOMETHING WENT TERRIBLY WRONG");
	}
	log::info("[EditorCommandWithSpriteAddedToCustomEditorTabEvent] button->getID(): {}", button->getID());
	log::info("[EditorCommandWithSpriteAddedToCustomEditorTabEvent] button->getTag(): {}", button->getTag());
	log::info("[EditorCommandWithSpriteAddedToCustomEditorTabEvent] sprite->getID(): {}", sprite->getID());
	log::info("[EditorCommandWithSpriteAddedToCustomEditorTabEvent] sprite->getTag(): {}", sprite->getTag());
	log::info("[EditorCommandWithSpriteAddedToCustomEditorTabEvent] name: {}", name);
}).leak();
*/

using namespace geode::prelude;

#define READONLY(mem, name, type) type get##name() const { return mem; };

namespace TolerableEditorCommands::API {
	class AddEditorCommandEvent final : public geode::Event<AddEditorCommandEvent, bool(const std::string&, const std::string&, const std::function<void(EditorUI*, CCMenuItemSpriteExtra*)>&, geode::Mod*)> {
	protected:
		std::string m_nodeID {};
		std::string m_name {};
		std::function<void(EditorUI*, CCMenuItemSpriteExtra*)> m_callback {};
		geode::Mod* m_mod {};
	public:
		using Event::Event;
		AddEditorCommandEvent(const std::string& nodeID, const std::string& name, const std::function<void(EditorUI*, CCMenuItemSpriteExtra*)>& callback, geode::Mod* mod) : m_nodeID(nodeID), m_name(name), m_callback(callback), m_mod(mod) {};
		READONLY(m_nodeID, NodeID, std::string);
		READONLY(m_name, Name, std::string);
		READONLY(m_callback, Callback, std::function<void(EditorUI*, CCMenuItemSpriteExtra*)>);
		READONLY(m_mod, Mod, geode::Mod*);
	};
	class AddEditorCommandWithSpriteEvent final : public geode::Event<AddEditorCommandWithSpriteEvent, bool(const std::string&, const std::string&, const std::function<void(EditorUI*, CCMenuItemSpriteExtra*)>&, const geode::Ref<CCSprite>&, geode::Mod*)> {
	protected:
		std::string m_nodeID {};
		std::string m_name {};
		std::function<void(EditorUI*, CCMenuItemSpriteExtra*)> m_callback {};
		geode::Ref<CCSprite> m_sprite {};
		geode::Mod* m_mod {};
	public:
		using Event::Event;
		AddEditorCommandWithSpriteEvent(const std::string& nodeID, const std::string& name, const std::function<void(EditorUI*, CCMenuItemSpriteExtra*)>& callback, const geode::Ref<CCSprite>& sprite, geode::Mod* mod) : m_nodeID(nodeID), m_name(name), m_callback(callback), m_sprite(sprite), m_mod(mod) {};
		READONLY(m_nodeID, NodeID, std::string);
		READONLY(m_name, Name, std::string);
		READONLY(m_callback, Callback, std::function<void(EditorUI*, CCMenuItemSpriteExtra*)>);
		READONLY(m_sprite, Sprite, geode::Ref<CCSprite>);
		READONLY(m_mod, Mod, geode::Mod*);
	};
	struct EditorCommandAddedEvent final : geode::Event<EditorCommandAddedEvent, bool(const geode::Ref<CCMenuItemSpriteExtra>&, const std::string&)> {
		using Event::Event;
	};
	struct EditorCommandWithSpriteAddedEvent final : geode::Event<EditorCommandWithSpriteAddedEvent, bool(const geode::Ref<CCMenuItemSpriteExtra>&, const geode::Ref<CCSprite>&, const std::string&)> {
		using Event::Event;
	};
	struct EditorCommandAddedToCustomEditorTabEvent final : geode::Event<EditorCommandAddedToCustomEditorTabEvent, bool(const geode::Ref<CCMenuItemSpriteExtra>&, const std::string&)> {
		using Event::Event;
	};
	struct EditorCommandWithSpriteAddedToCustomEditorTabEvent final : geode::Event<EditorCommandWithSpriteAddedToCustomEditorTabEvent, bool(const geode::Ref<CCMenuItemSpriteExtra>&, const geode::Ref<CCSprite>&, const std::string&)> {
		using Event::Event;
	};
	geode::Result<> addEditorCommand(const std::string& nodeID, const std::string& name, const std::function<void(EditorUI*, CCMenuItemSpriteExtra*)>& callback) {
		if (nodeID.empty() || !geode::utils::string::startsWith(nodeID, fmt::format("{}/", geode::Mod::get()->getID()))) {
		    log::error("[TolerableEditorCommands API] NO VALID NODE ID WAS PROVIDED! BAD!! >:((");
			return Err("[TolerableEditorCommands API] NO VALID NODE ID WAS PROVIDED! BAD!! >:((");
		}
		if (name.empty()) {
			log::error("[TolerableEditorCommands API] NO NAME WAS PROVIDED! BAD!! >:((");
			return Err("[TolerableEditorCommands API] NO NAME WAS PROVIDED! BAD!! >:((");
		}
		AddEditorCommandEvent().send(nodeID, name, callback, geode::getMod());
		return Ok();
	}
	geode::Result<> addEditorCommandWithSprite(const std::string& nodeID, const std::string& name, const std::function<void(EditorUI*, CCMenuItemSpriteExtra*)>& callback, const geode::Ref<CCSprite>& sprite) {
		if (nodeID.empty() || !geode::utils::string::startsWith(nodeID, fmt::format("{}/", geode::Mod::get()->getID()))) {
		    log::error("[TolerableEditorCommands API] NO VALID NODE ID WAS PROVIDED! BAD!! >:((");
			return Err("[TolerableEditorCommands API] NO VALID NODE ID WAS PROVIDED! BAD!! >:((");
		}
		if (name.empty()) {
			log::error("[TolerableEditorCommands API] NO NAME WAS PROVIDED! BAD!! >:((");
			return Err("[TolerableEditorCommands API] NO NAME WAS PROVIDED! BAD!! >:((");
		}
		if (!sprite || sprite->isUsingFallback()) {
			log::error("[TolerableEditorCommands API] NO SPRITE WAS PROVIDED! BAD!! >:((");
			return Err("[TolerableEditorCommands API] NO SPRITE WAS PROVIDED! BAD!! >:((");
		}
		AddEditorCommandWithSpriteEvent().send(nodeID, name, callback, sprite, geode::getMod());
		return Ok();
	}
}