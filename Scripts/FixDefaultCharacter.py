import unreal

# D: drive project paths only
MAP_PATH = "/Game/AstraArena/Maps/Dev/AAO_DevSandbox"
CHAR_DIR = "/Game/AstraArena/Characters"
BP_PATH = f"{CHAR_DIR}/BP_AAO_Player"
MESH_PATH = "/Game/AstraArena/Characters/Mannequins/Meshes/SKM_Manny_Simple"
ANIM_PATH = "/Game/AstraArena/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed"
GAME_MODE_PATH = "/Script/Unreal_MMORPG.MMORPGGameMode"
CPP_CHAR_PATH = "/Script/Unreal_MMORPG.MMORPGCharacter"
SPAWN = unreal.Vector(0.0, 0.0, 300.0)
ROT = unreal.Rotator(0.0, 0.0, 0.0)


def ensure_blueprint_player() -> unreal.Blueprint | None:
    if unreal.EditorAssetLibrary.does_asset_exist(BP_PATH):
        return unreal.EditorAssetLibrary.load_asset(BP_PATH)

    parent = unreal.load_class(None, CPP_CHAR_PATH)
    if parent is None:
        unreal.log_error("AAO: MMORPGCharacter C++ class not found. Compile project first.")
        return None

    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", parent)

    tools = unreal.AssetToolsHelpers.get_asset_tools()
    bp = tools.create_asset("BP_AAO_Player", CHAR_DIR, unreal.Blueprint, factory)
    if bp is None:
        return None

    unreal.BlueprintEditorLibrary.compile_blueprint(bp)

    mesh_asset = unreal.EditorAssetLibrary.load_asset(MESH_PATH)

    if mesh_asset and bp.generated_class():
        cdo = unreal.get_default_object(bp.generated_class())
        mesh_comp = cdo.get_editor_property("mesh")
        mesh_comp.set_editor_property("skeletal_mesh_asset", mesh_asset)
        # Skip broken anim BP — mannequin mesh still shows in T-pose

    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    unreal.EditorAssetLibrary.save_asset(BP_PATH)
    unreal.log("AAO: Created BP_AAO_Player with mannequin mesh.")
    return bp


def get_spawn_class():
    if unreal.EditorAssetLibrary.does_asset_exist(BP_PATH):
        bp = unreal.EditorAssetLibrary.load_asset(BP_PATH)
        unreal.BlueprintEditorLibrary.compile_blueprint(bp)
        if bp.generated_class():
            return bp.generated_class()

    return unreal.load_class(None, CPP_CHAR_PATH)


def place_character():
    actor_class = get_spawn_class()
    if actor_class is None:
        unreal.log_error("AAO: No character class to spawn.")
        return

    subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

    for actor in subsystem.get_all_level_actors():
        if actor and actor.get_actor_label() in ("AAO_PlayerPreview", "BP_AAO_Player"):
            subsystem.destroy_actor(actor)

    actor = subsystem.spawn_actor_from_class(actor_class, SPAWN, ROT)
    actor.set_actor_label("BP_AAO_Player")
    subsystem.set_selected_level_actors([actor])
    unreal.log("AAO: Placed player with mannequin in level.")


def place_player_start():
    subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    for actor in subsystem.get_all_level_actors():
        if actor and actor.get_class() == unreal.PlayerStart:
            subsystem.set_actor_transform(actor, unreal.Transform(ROT, SPAWN, unreal.Vector(1, 1, 1)))
            actor.set_actor_label("AAO_PlayerStart")
            return

    ps = subsystem.spawn_actor_from_class(unreal.PlayerStart, SPAWN, ROT)
    ps.set_actor_label("AAO_PlayerStart")


def set_game_mode():
    editor_subsystem = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)
    world = editor_subsystem.get_editor_world()
    if world is None:
        return

    gm_class = unreal.load_class(None, GAME_MODE_PATH)
    if gm_class:
        world.get_world_settings().set_editor_property("default_game_mode", gm_class)


def run():
    if not unreal.EditorAssetLibrary.does_asset_exist(MAP_PATH):
        unreal.log_error(f"AAO: Map missing on D: project — {MAP_PATH}")
        return

    unreal.EditorLoadingAndSavingUtils.load_map(MAP_PATH)
    ensure_blueprint_player()
    place_player_start()
    place_character()
    set_game_mode()
    unreal.EditorLoadingAndSavingUtils.save_current_level()
    unreal.log("AAO: DONE — open AAO_DevSandbox, click BP_AAO_Player, press F to see mannequin.")


if __name__ == "__main__":
    run()
