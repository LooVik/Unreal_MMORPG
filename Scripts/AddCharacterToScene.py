import unreal

MAP_PATH = "/Game/AstraArena/Maps/Dev/AAO_DevSandbox"
CHARACTER_CLASS_PATH = "/Script/Unreal_MMORPG.MMORPGCharacter"
GAME_MODE_CLASS_PATH = "/Script/Unreal_MMORPG.MMORPGGameMode"
SPAWN_LOCATION = unreal.Vector(0.0, 0.0, 300.0)
SPAWN_ROTATION = unreal.Rotator(0.0, 0.0, 0.0)


def load_level() -> None:
    if not unreal.EditorAssetLibrary.does_asset_exist(MAP_PATH):
        unreal.log_error(f"Map not found: {MAP_PATH}")
        return
    unreal.EditorLoadingAndSavingUtils.load_map(MAP_PATH)


def find_actor_by_class(actor_class) -> unreal.Actor | None:
    subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    for actor in subsystem.get_all_level_actors():
        if actor and actor.get_class() == actor_class:
            return actor
    return None


def spawn_character() -> None:
    character_class = unreal.load_class(None, CHARACTER_CLASS_PATH)
    if character_class is None:
        unreal.log_error(f"Could not load class: {CHARACTER_CLASS_PATH}")
        return

    subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

    existing = find_actor_by_class(character_class)
    if existing:
        subsystem.set_actor_transform(existing, unreal.Transform(SPAWN_ROTATION, SPAWN_LOCATION, unreal.Vector(1, 1, 1)))
        subsystem.set_selected_level_actors([existing])
        unreal.log("AAO: MMORPGCharacter already in level — moved to center.")
        return

    actor = subsystem.spawn_actor_from_class(character_class, SPAWN_LOCATION, SPAWN_ROTATION)
    actor.set_actor_label("AAO_PlayerPreview")
    subsystem.set_selected_level_actors([actor])
    unreal.log("AAO: MMORPGCharacter placed in level.")


def spawn_player_start() -> None:
    subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    player_start_class = unreal.PlayerStart

    existing = find_actor_by_class(player_start_class)
    if existing:
        subsystem.set_actor_transform(existing, unreal.Transform(SPAWN_ROTATION, SPAWN_LOCATION, unreal.Vector(1, 1, 1)))
        unreal.log("AAO: PlayerStart already in level — moved to center.")
        return

    actor = subsystem.spawn_actor_from_class(player_start_class, SPAWN_LOCATION, SPAWN_ROTATION)
    actor.set_actor_label("AAO_PlayerStart")
    unreal.log("AAO: PlayerStart placed in level.")


def set_game_mode() -> None:
    world = unreal.EditorLevelLibrary.get_editor_world()
    if world is None:
        return

    world_settings = world.get_world_settings()
    game_mode_class = unreal.load_class(None, GAME_MODE_CLASS_PATH)
    if game_mode_class:
        world_settings.set_editor_property("default_game_mode", game_mode_class)
        unreal.log("AAO: GameMode set to MMORPGGameMode.")


def save_level() -> None:
    unreal.EditorLoadingAndSavingUtils.save_current_level()
    unreal.log("AAO: Level saved. Select AAO_PlayerPreview in World Outliner to inspect the character.")


def run() -> None:
    load_level()
    spawn_player_start()
    spawn_character()
    set_game_mode()
    save_level()
    unreal.log("AAO: Done — you should see the mannequin on the floor. Press Play (green button) to control it.")


if __name__ == "__main__":
    run()
