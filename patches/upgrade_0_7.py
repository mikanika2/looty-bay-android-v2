#!/usr/bin/env python3
"""Apply the Looty Bay 0.7 visual/gameplay polish to the extracted Godot project."""
from pathlib import Path
import sys

if len(sys.argv) != 2:
    raise SystemExit("usage: upgrade_0_7.py <project-dir>")
root = Path(sys.argv[1])
script = root / "scripts" / "main.gd"
project = root / "project.godot"
if not script.is_file() or not project.is_file():
    raise SystemExit(f"Not a Godot project: {root}")
s = script.read_text(encoding="utf-8")

def replace_once(old: str, new: str, label: str) -> None:
    global s
    if new in s:
        return
    if old not in s:
        raise SystemExit(f"Could not apply upgrade patch: {label}")
    s = s.replace(old, new, 1)

replace_once("var player_weapon: MeshInstance3D\n", "var player_weapon: MeshInstance3D\nvar loot_bag: Node3D\nvar mask_mesh: MeshInstance3D\n", "player gear fields")
replace_once("\tpack.material_override = _mat(Color(0.10,0.13,0.12))\n\tplayer.add_child(pack)\n\tfor side in [-1.0, 1.0]:\n", """\tpack.material_override = _mat(Color(0.10,0.13,0.12))
\tplayer.add_child(pack)
\t# A visible extraction bag makes the risk/reward loop readable at a glance.
\tloot_bag = Node3D.new()
\tloot_bag.name = "LootBag"
\tloot_bag.position = Vector3(0, 1.12, 0.48)
\tvar bag_body := MeshInstance3D.new()
\tvar bag_mesh := BoxMesh.new()
\tbag_mesh.size = Vector3(0.58, 0.68, 0.30)
\tbag_body.mesh = bag_mesh
\tbag_body.material_override = _mat(Color(0.19, 0.16, 0.12))
\tloot_bag.add_child(bag_body)
\tvar bag_roll := MeshInstance3D.new()
\tvar roll_mesh := SphereMesh.new()
\troll_mesh.radius = 0.23
\troll_mesh.height = 0.28
\tbag_roll.mesh = roll_mesh
\tbag_roll.position = Vector3(0, 0.31, 0.02)
\tbag_roll.material_override = _mat(Color(0.28, 0.23, 0.16))
\tloot_bag.add_child(bag_roll)
\tvar bag_tag := MeshInstance3D.new()
\tvar tag_mesh := BoxMesh.new()
\ttag_mesh.size = Vector3(0.42, 0.055, 0.025)
\tbag_tag.mesh = tag_mesh
\tbag_tag.position = Vector3(0, -0.08, -0.16)
\tbag_tag.material_override = _mat(Color(0.72, 0.48, 0.20))
\tloot_bag.add_child(bag_tag)
\tloot_bag.visible = false
\tplayer.add_child(loot_bag)
\tfor side in [-1.0, 1.0]:
""", "loot backpack model")
replace_once("\thair.material_override = _mat(Color(0.055, 0.045, 0.04))\n\tplayer.add_child(hair)\n\tfor side in [-1.0, 1.0]:\n", """\thair.material_override = _mat(Color(0.055, 0.045, 0.04))
\tplayer.add_child(hair)
\tmask_mesh = MeshInstance3D.new()
\tvar mask_shape := BoxMesh.new()
\tmask_shape.size = Vector3(0.36, 0.17, 0.075)
\tmask_mesh.mesh = mask_shape
\tmask_mesh.position = Vector3(0, 1.88, -0.235)
\tmask_mesh.material_override = _mat(Color(0.035, 0.045, 0.05))
\tmask_mesh.visible = masked
\tplayer.add_child(mask_mesh)
\tfor side in [-1.0, 1.0]:
""", "visible criminal mask")
replace_once("\t_update_hud()\n\tif Input.is_action_just_pressed(\"interact\"):", "\t_update_player_gear()\n\t_update_hud()\n\tif Input.is_action_just_pressed(\"interact\"):", "gear refresh")
replace_once("func _build_camera() -> void:\n", """func _update_player_gear() -> void:
\tif loot_bag != null:
\t\tloot_bag.visible = loot > 0 and current_vehicle == null
\t\tvar fullness := clampf(float(loot) / float(LOOT_CAPACITY), 0.0, 1.0)
\t\tloot_bag.scale = Vector3.ONE * (0.78 + fullness * 0.32)
\tif mask_mesh != null:
\t\tmask_mesh.visible = masked

func _build_camera() -> void:
""", "gear visual update function")
replace_once("""\tvar sign_mesh := Label3D.new()
\tsign_mesh.text = label
\tsign_mesh.font_size = 48
\tsign_mesh.pixel_size = 0.012
\tsign_mesh.modulate = Color(0.95, 0.77, 0.53)
\tsign_mesh.position = pos + Vector3(0, 1.2, size.z * 0.5 + 0.3)
\tadd_child(sign_mesh)
\ttargets.append({"name": label, "position": pos, "radius": max(size.x, size.z) * 0.72})
""", """\t_add_box("FacadeSignPlate", pos + Vector3(0, 1.2, size.z * 0.5 + 0.22), Vector3(minf(size.x * 0.78, 13.0), 1.05, 0.22), Color(0.055, 0.075, 0.08), false)
\tvar sign_mesh := Label3D.new()
\tsign_mesh.text = label.replace("_", " ")
\tsign_mesh.font_size = 48
\tsign_mesh.pixel_size = 0.012
\tsign_mesh.modulate = Color(0.98, 0.72, 0.42) if label in ["MARKET", "JEWELRY", "FENCE", "DOCKS"] else Color(0.82, 0.86, 0.84)
\tsign_mesh.position = pos + Vector3(0, 1.2, size.z * 0.5 + 0.36)
\tadd_child(sign_mesh)
\t# Stronger facade framing and shopfronts break up the large flat low-poly walls.
\t_add_box("FacadeLintel", pos + Vector3(0, size.y * 0.5 - 0.42, size.z * 0.5 + 0.14), Vector3(size.x + 0.28, 0.22, 0.30), color.darkened(0.30), false)
\tfor side in [-1.0, 1.0]:
\t\t_add_box("FacadeColumn", pos + Vector3(side * (size.x * 0.48), 0, size.z * 0.5 + 0.14), Vector3(0.28, size.y, 0.30), color.lightened(0.10), false)
\tif label in ["MARKET", "JEWELRY", "MOTEL"]:
\t\t_add_box("ShopAwning", pos + Vector3(0, -size.y * 0.22, size.z * 0.5 + 0.72), Vector3(size.x * 0.76, 0.30, 1.15), Color(0.36, 0.16, 0.10) if label == "MOTEL" else Color(0.13, 0.22, 0.24), false)
\t\tfor awning_index in range(5):
\t\t\tvar stripe_x := -size.x * 0.34 + float(awning_index) * size.x * 0.17
\t\t\t_add_box("AwningStripe", pos + Vector3(stripe_x, -size.y * 0.22, size.z * 0.5 + 0.74), Vector3(0.10, 0.32, 1.18), Color(0.72, 0.56, 0.36), false)
\tif label in ["MARKET", "JEWELRY", "BANK", "POLICE"]:
\t\tvar entrance_light := OmniLight3D.new()
\t\tentrance_light.light_color = Color(1.0, 0.68, 0.40)
\t\tentrance_light.light_energy = 0.42
\t\tentrance_light.omni_range = 9.0
\t\tentrance_light.position = pos + Vector3(0, 1.4, size.z * 0.5 + 1.8)
\t\tadd_child(entrance_light)
\ttargets.append({"name": label, "position": pos, "radius": max(size.x, size.z) * 0.72})
""", "storefront and facade details")
replace_once("""\tvar offset := Vector3(-53 + float(base_parts % 3) * 4, 1.1, 78 + float(base_parts / 3) * 4)
\t_add_box("BaseModule", offset, Vector3(3.2, 2.2, 3.2), Color(0.36,0.39,0.35), true)
\tobjective_label.text = "Построен модуль убежища #%d" % base_parts
\t_save_game()


func _restore_base() -> void:
\tfor index in range(1, base_parts + 1):
\t\tvar offset := Vector3(-53.0 + float(index % 3) * 4.0, 1.1, 78.0 + float(index / 3) * 4.0)
\t\t_add_box("BaseModule", offset, Vector3(3.2, 2.2, 3.2), Color(0.36,0.39,0.35), true)
""", """\t_place_base_module(base_parts)
\tobjective_label.text = "Построен модуль убежища #%d · база расширена" % base_parts
\t_save_game()


func _place_base_module(index: int) -> void:
\tvar offset := Vector3(-53.0 + float(index % 3) * 4.0, 1.1, 78.0 + float(index / 3) * 4.0)
\t_add_box("BaseModule", offset, Vector3(3.2, 2.2, 3.2), Color(0.30, 0.33, 0.31), true)
\t_add_box("BaseRoof", offset + Vector3(0, 1.18, 0), Vector3(3.45, 0.18, 3.45), Color(0.12, 0.15, 0.15), false)
\t_add_box("BaseDoor", offset + Vector3(0, -0.18, -1.63), Vector3(0.92, 1.75, 0.10), Color(0.10, 0.12, 0.12), false)
\t_add_box("BaseWindow", offset + Vector3(1.08, 0.25, -1.64), Vector3(0.78, 0.62, 0.08), Color(0.055, 0.12, 0.14), false)
\tif index % 2 == 0:
\t\t_add_box("BaseStorageCrate", offset + Vector3(0.65, -0.25, 0.55), Vector3(1.0, 0.95, 0.9), Color(0.30, 0.22, 0.13), false)
\telse:
\t\t_add_box("BaseWorkbench", offset + Vector3(-0.55, -0.10, 0.55), Vector3(1.65, 0.18, 0.72), Color(0.22, 0.18, 0.13), false)
\t\t_add_box("WorkbenchLeg", offset + Vector3(-0.55, -0.62, 0.55), Vector3(1.45, 0.90, 0.12), Color(0.12, 0.14, 0.14), false)
\tvar base_lamp := OmniLight3D.new()
\tbase_lamp.light_color = Color(1.0, 0.72, 0.43)
\tbase_lamp.light_energy = 0.35
\tbase_lamp.omni_range = 5.0
\tbase_lamp.position = offset + Vector3(0, 1.75, -1.9)
\tadd_child(base_lamp)


func _restore_base() -> void:
\tfor index in range(1, base_parts + 1):
\t\t_place_base_module(index)
""", "detailed base module construction")
replace_once("""\t\tvar state_text := "ЗА РУЛЁМ: " + vehicle_label if current_vehicle != null else "ПЕШКОМ"
\t\thud.text = "НАЛИЧНЫЕ  $%d    БАНК  $%d\\nЛУТ  %d/%d    HP  %d    БРОНЯ  %d%%\\nРОЗЫСК  %d/5    %s  %d/%d\\n%s" % [cash, bank, loot, LOOT_CAPACITY, int(hp), int(armor), heat, weapon_name, ammo, reserve_ammo, state_text]
""", """\t\tvar state_text := "ЗА РУЛЁМ: " + vehicle_label if current_vehicle != null else "ПЕШКОМ"
\t\tvar role_text := "ПРЕСТУПНИК · МАСКА" if masked else "МИРНЫЙ ЖИТЕЛЬ"
\t\tvar wanted_text := "★".repeat(heat) + "☆".repeat(5 - heat)
\t\thud.text = "НАЛИЧНЫЕ  $%d    БАНК  $%d\\nДОБЫЧА  %d/%d    HP  %d    БРОНЯ  %d%%\\nРОЗЫСК  %s    %s\\n%s  ·  %s  %d/%d" % [cash, bank, loot, LOOT_CAPACITY, int(hp), int(armor), wanted_text, role_text, state_text, weapon_name, ammo, reserve_ammo]
""", "expanded crime HUD")
script.write_text(s, encoding="utf-8")
p = project.read_text(encoding="utf-8").replace('config/name="Looty Bay Mobile 0.6"', 'config/name="Looty Bay Mobile 0.7"').replace('config/version="0.6.0"', 'config/version="0.7.0"')
project.write_text(p, encoding="utf-8")
print("Looty Bay 0.7 visual/gameplay polish applied")
