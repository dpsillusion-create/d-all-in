"""ARKFALL - erzeugt Graybox-Maps (L_Hub, L_Mission, L_Transition).

Ausfuehren im Unreal Editor: Tools > Execute Python Script... > diese Datei.
Ueberschreibt KEINE bestehenden Maps (wird uebersprungen, wenn vorhanden).
"""
import unreal

MAP_DIR = "/Game/ARKFALL/Maps"
CUBE = "/Engine/BasicShapes/Cube.Cube"

les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)


def new_level(path):
    if unreal.EditorAssetLibrary.does_asset_exist(path):
        unreal.log_warning(f"[ARKFALL] {path} existiert bereits - uebersprungen")
        return False
    try:
        ok = les.new_level(path, False)  # nicht partitioniert
    except TypeError:
        ok = les.new_level(path)
    if not ok:
        unreal.log_error(f"[ARKFALL] Konnte {path} nicht erstellen")
    return ok


def spawn(cls, loc, rot=(0, 0, 0), label=None):
    a = eas.spawn_actor_from_class(cls, unreal.Vector(*loc), unreal.Rotator(*rot))
    if label:
        a.set_actor_label(label)
    return a


def block(loc, scale, label):
    a = spawn(unreal.StaticMeshActor, loc, label=label)
    a.static_mesh_component.set_static_mesh(unreal.load_asset(CUBE))
    a.set_actor_scale3d(unreal.Vector(*scale))
    return a


def lighting():
    spawn(unreal.DirectionalLight, (0, 0, 1000), (-45, 30, 0), "Sun")
    spawn(unreal.SkyLight, (0, 0, 800), label="SkyLight")
    spawn(unreal.SkyAtmosphere, (0, 0, 0), label="SkyAtmosphere")
    spawn(unreal.ExponentialHeightFog, (0, 0, 0), label="Fog")


def player_starts(center, count=4):
    for i in range(count):
        spawn(unreal.PlayerStart, (center[0] + i * 150, center[1], center[2] + 100), label=f"PlayerStart_{i}")


def build_hub():
    if not new_level(f"{MAP_DIR}/L_Hub"):
        return
    lighting()
    block((0, 0, -50), (40, 40, 1), "Hub_Floor")
    for i, (x, y, sx, sy) in enumerate([(2000, 0, 1, 40), (-2000, 0, 1, 40), (0, 2000, 40, 1), (0, -2000, 40, 1)]):
        block((x, y, 250), (sx, sy, 6), f"Hub_Wall_{i}")
    block((1200, 0, 50), (2, 4, 1.5), "Hub_MissionTerminal_Placeholder")
    block((-600, 800, 150), (6, 2, 3), "Hub_Platform")
    player_starts((-800, 0, 0))
    les.save_current_level()


def build_mission():
    if not new_level(f"{MAP_DIR}/L_Mission"):
        return
    lighting()
    block((0, 0, -50), (80, 80, 1), "Mission_Floor")
    for i in range(8):
        block((-2500 + i * 700, (i % 3 - 1) * 900, 100), (2, 2, 3 + (i % 3)), f"Mission_Pillar_{i}")
    block((3000, 0, 200), (6, 6, 4), "Mission_Objective_Placeholder")
    player_starts((-3500, 0, 0))
    les.save_current_level()


def build_transition():
    new_level(f"{MAP_DIR}/L_Transition") and les.save_current_level()


build_hub()
build_mission()
build_transition()
unreal.log("[ARKFALL] Graybox-Maps fertig.")
