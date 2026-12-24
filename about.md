# TolerableEditorCommands
A sane(r) approach for using (and adding) Editor Commands. API included.

- Add the Editor Commands to a custom Editor tab
- Change the text alignment or size of button labels
- Hide the Editor Commands toggle button entirely *(in favor of moving them to a custom Editor tab!)*
- Increased width and height constraints
- Reset the Editor Command menu's window size

Much like the parenthetical comments at the beginning suggest, this mod doubles as an API that streamlines the process of adding buttons to the Editor Commands menu:

```
#include <raydeeux.tolerableeditorcommands/api.hpp>

$on_game(Loaded) {
    (void) TolerableEditorCommands::API::addEditorCommand(
        "print-hello-world"_spr,
        "Print Hello World!",
        [](EditorUI* editorUI, CCMenuItemSpriteExtra* sender) {
            Notification::create(fmt::format("Hello world!\nCurrently editing: {}", editorUI->m_editorLayer->m_level->m_levelName))->show();
        }
    );
    
    (void) TolerableEditorCommands::API::addEditorCommand(
        "rickroll"_spr,
        "Rickroll Copypasta + Notification",
        [](EditorUI* editorUI, CCMenuItemSpriteExtra* sender) {
            Notification* notif = Notification::create("We're no strangers to love\nYou know the rules and so do I");
            notif->setScale(.25f);
            notif->show();
        }
    );
}
```

You can even add your own sprite icons to your custom editor commands:

```
#include <raydeeux.tolerableeditorcommands/api.hpp>

$on_game(Loaded) {
    // using plain CCSprite
    auto fooBarSaveExit = TolerableEditorCommands::API::addEditorCommandWithSprite(
		"save-and-exit-with-sprite"_spr,
		"Save + Exit (w/sprite!)",
		[](EditorUI* editorUI, CCMenuItemSpriteExtra* sender) {
			EditorPauseLayer::create(editorUI->m_editorLayer)->onSaveAndExit(sender);
			// this will legitimately exit the editor!!!
		},
		geode::Ref(CCSprite::createWithSpriteFrameName("geode.loader/save.png"))
	);
	if (fooBarSaveExit.isErr()) {
		log::error("Adding fooBarSaveExit failed!!!! Double-check the CCSprite pointer!!!!");
	}

    // using LazySprite
    geode::LazySprite* foo = geode::LazySprite::create({40.f, 40.f}, false);
    foo->loadFromUrl("https://taskmaster.tv/apple-touch-icon.png");
    geode::Ref<CCSprite> bar = foo;
    auto fooBarTaskmaster = TolerableEditorCommands::API::addEditorCommandWithSprite(
        "taskmaster-with-sprite"_spr,
        "Taskmaster (UK) [the Original] {Channel 4 / Dave} (w/sprite!)",
        [](EditorUI* editorUI, CCMenuItemSpriteExtra* sender) {
            Notification * notif = Notification::create(fmt::format("Level Build Stats, First Open: {}\n\nTaskmaster is a British comedy panel game show created by comedian Alex Horne.\nIt is presented by Greg Davies, as the Taskmaster, and Horne, as the Taskmaster's assistant.", asp::time::SystemTime::fromUnix(editorUI->m_editorLayer->m_buildStats.m_firstOpen).toString()));
            notif->setScale(.25f);
            notif->show();
        },
        bar
    );
    if (fooBarTaskmaster.isErr()) {
        log::error("Adding fooBarTaskmaster failed!!!! Double-check the CCSprite pointer!!!!");
    }
}
```

Featuring past sprite work from [Brift](https://twitter.com/BriftXD) previously featured in Tinker.

Also check out [Humanslop Editor Windows](mod:nwo5.humanslop-editor-windows) (as featured in this mod's logo) for a slightly more usable Editor Commands window!

<mod:nwo5.humanslop-editor-windows>

This [Geode mod](https://geode-sdk.org) is licensed under LGPLv2. To report bugs or get help with using my mods, press the Discord button in the lower left corner.