import unreal

CONTENT_ROOT = "/Game/AstraArena"
INPUT_PATH = f"{CONTENT_ROOT}/Input"
MAP_PATH = f"{CONTENT_ROOT}/Maps/Dev"
DEV_MAP = f"{MAP_PATH}/AAO_DevSandbox"


def ensure_folder(path: str) -> None:
    if not unreal.EditorAssetLibrary.does_directory_exist(path):
        unreal.EditorAssetLibrary.make_directory(path)


def create_input_action(name: str, value_type) -> unreal.InputAction:
    asset_path = f"{INPUT_PATH}/{name}"
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        return unreal.EditorAssetLibrary.load_asset(asset_path)

    factory = unreal.InputActionFactory()
    action = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
        name, INPUT_PATH, unreal.InputAction, factory
    )
    action.set_editor_property("value_type", value_type)
    unreal.EditorAssetLibrary.save_asset(asset_path)
    return action


def create_mapping_context(
    move_fwd, move_right, look, jump
) -> unreal.InputMappingContext:
    asset_path = f"{INPUT_PATH}/IMC_AAO_Default"
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        return unreal.EditorAssetLibrary.load_asset(asset_path)

    factory = unreal.InputMappingContextFactory()
    imc = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
        "IMC_AAO_Default", INPUT_PATH, unreal.InputMappingContext, factory
    )

    imc.map_key(move_fwd, unreal.Key.W)
    imc.map_key(move_fwd, unreal.Key.S)
    imc.map_key(move_right, unreal.Key.D)
    imc.map_key(move_right, unreal.Key.A)
    imc.map_key(look, unreal.Key.MOUSE_X)
    imc.map_key(look, unreal.Key.MOUSE_Y)
    imc.map_key(jump, unreal.Key.SPACE_BAR)

    unreal.EditorAssetLibrary.save_asset(asset_path)
    return imc


def create_dev_map() -> None:
    ensure_folder(MAP_PATH)
    if unreal.EditorAssetLibrary.does_asset_exist(DEV_MAP):
        unreal.EditorLevelLibrary.load_level(DEV_MAP)
        return

    unreal.EditorLevelLibrary.new_level("/Engine/Maps/Templates/OpenWorld")
    unreal.EditorLevelLibrary.save_level(DEV_MAP)


def set_project_maps() -> None:
    settings = unreal.get_default_object(unreal.GameMapsSettings)
    settings.set_editor_property("editor_startup_map", unreal.SoftObjectPath(DEV_MAP))
    settings.set_editor_property("game_default_map", unreal.SoftObjectPath(DEV_MAP))
    settings.save_config()


def run_setup() -> None:
    ensure_folder(CONTENT_ROOT)
    ensure_folder(INPUT_PATH)
    ensure_folder(MAP_PATH)

    move_fwd = create_input_action("IA_AAO_MoveForward", unreal.InputActionValueType.AXIS1D)
    move_right = create_input_action("IA_AAO_MoveRight", unreal.InputActionValueType.AXIS1D)
    look = create_input_action("IA_AAO_Look", unreal.InputActionValueType.AXIS2D)
    jump = create_input_action("IA_AAO_Jump", unreal.InputActionValueType.BOOLEAN)
    create_mapping_context(move_fwd, move_right, look, jump)
    create_dev_map()
    set_project_maps()

    unreal.log("Astra Arena setup done. Save all, then press Play.")


if __name__ == "__main__":
    run_setup()
