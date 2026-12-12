# This is a generated file! Please edit source .ksy file and use kaitai-struct-compiler to rebuild
# type: ignore

import kaitaistruct
from kaitaistruct import KaitaiStruct, KaitaiStream, BytesIO
from enum import IntEnum


if getattr(kaitaistruct, 'API_VERSION', (0, 9)) < (0, 11):
    raise Exception("Incompatible Kaitai Struct Python API: 0.11 or later is required, but you have %s" % (kaitaistruct.__version__))

class P(KaitaiStruct):

    class BlockType(IntEnum):
        end = 0
        texture_animations = 1
        texture_scripts = 2
        effect_timelines = 3
        curves = 4
        effect_definitions = 5
        effect_scripts = 8
        effect_settings = 9
        effect_locators = 10
        vibration_patterns = 11
        sfx_bank = 12
        sample_stream = 13
        type14 = 14
    def __init__(self, _io, _parent=None, _root=None):
        super(P, self).__init__(_io)
        self._parent = _parent
        self._root = _root or self
        self._read()

    def _read(self):
        self.blocks = []
        i = 0
        while True:
            _ = P.Block(self._io, self, self._root)
            self.blocks.append(_)
            if _.size == 0:
                break
            i += 1


    def _fetch_instances(self):
        pass
        for i in range(len(self.blocks)):
            pass
            self.blocks[i]._fetch_instances()


    class ActorCommandEvent(KaitaiStruct):

        class Command(IntEnum):
            apply_target_effect = 0
            apply_source_effect = 1
            activate_map_tile = 2
            start_trail = 3
            stop_trails = 4
            set_locator_flag = 5
            pause_script = 6
            freeze_cloudstone = 7
            end_source_actor_loop = 8
            reattach_locator = 9
            set_weapon_glow = 10
            play_actor_animation = 11
            unlock_map_lock = 12
            camera_look_at_locator = 13
            camera_reset = 14
            open_battle_ability_window = 15
        def __init__(self, _io, _parent=None, _root=None):
            super(P.ActorCommandEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.command = KaitaiStream.resolve_enum(P.ActorCommandEvent.Command, self._io.read_bits_int_le(7))
            self.arg0 = self._io.read_u1()
            self.arg1 = self._io.read_u1()


        def _fetch_instances(self):
            pass


    class AkaoSfx(KaitaiStruct):
        def __init__(self, size, _io, _parent=None, _root=None):
            super(P.AkaoSfx, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.size = size
            self._read()

        def _read(self):
            self.magic = self._io.read_bytes(4)
            if not self.magic == b"\x41\x4B\x41\x4F":
                raise kaitaistruct.ValidationNotEqualError(b"\x41\x4B\x41\x4F", self.magic, self._io, u"/types/akao_sfx/seq/0")
            self.id = self._io.read_u2le()
            self.length = self._io.read_u2le()
            if not self.length == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.length, self._io, u"/types/akao_sfx/seq/2")
            self.flags = self._io.read_bits_int_le(15)
            self.multi_voice = self._io.read_bits_int_le(1) != 0
            self.timestamp = self._io.read_bytes(6)
            if not self.timestamp == b"\x00\x00\x00\x00\x00\x00":
                raise kaitaistruct.ValidationNotEqualError(b"\x00\x00\x00\x00\x00\x00", self.timestamp, self._io, u"/types/akao_sfx/seq/5")
            self.data = self._io.read_bytes(self.size - 16)


        def _fetch_instances(self):
            pass


    class Block(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Block, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.size = self._io.read_u2le()
            self.type = KaitaiStream.resolve_enum(P.BlockType, self._io.read_u2le())
            if self.size != 0:
                pass
                _on = self.type
                if _on == P.BlockType.curves:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.Curves(_io__raw_body, self, self._root)
                elif _on == P.BlockType.effect_definitions:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.EffectDefinitions(_io__raw_body, self, self._root)
                elif _on == P.BlockType.effect_locators:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.EffectLocators(_io__raw_body, self, self._root)
                elif _on == P.BlockType.effect_scripts:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.EffectScripts(_io__raw_body, self, self._root)
                elif _on == P.BlockType.effect_settings:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.EffectSettings(_io__raw_body, self, self._root)
                elif _on == P.BlockType.effect_timelines:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.EffectTimelines(_io__raw_body, self, self._root)
                elif _on == P.BlockType.sample_stream:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.SampleStream(_io__raw_body, self, self._root)
                elif _on == P.BlockType.sfx_bank:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.SfxBank(_io__raw_body, self, self._root)
                elif _on == P.BlockType.texture_animations:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.TextureAnimations(_io__raw_body, self, self._root)
                elif _on == P.BlockType.texture_scripts:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.TextureScripts(_io__raw_body, self, self._root)
                elif _on == P.BlockType.vibration_patterns:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.VibrationPatterns(_io__raw_body, self, self._root)
                else:
                    pass
                    self.body = self._io.read_bytes(self.size - 4)



        def _fetch_instances(self):
            pass
            if self.size != 0:
                pass
                _on = self.type
                if _on == P.BlockType.curves:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.effect_definitions:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.effect_locators:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.effect_scripts:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.effect_settings:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.effect_timelines:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.sample_stream:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.sfx_bank:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.texture_animations:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.texture_scripts:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.vibration_patterns:
                    pass
                    self.body._fetch_instances()
                else:
                    pass



    class CameraShakeEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.CameraShakeEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.reserved0 = self._io.read_bits_int_le(7)
            if not self.reserved0 == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved0, self._io, u"/types/camera_shake_event/seq/1")
            self.reserved1 = self._io.read_u2le()
            if not self.reserved1 == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved1, self._io, u"/types/camera_shake_event/seq/2")
            self.lateral = self._io.read_bits_int_le(1) != 0
            self.vertical = self._io.read_bits_int_le(1) != 0
            self.forward = self._io.read_bits_int_le(1) != 0
            self.roll = self._io.read_bits_int_le(1) != 0
            self.pattern = self._io.read_bits_int_le(5)
            self.amplitude = self._io.read_bits_int_le(7)
            self.frequency_is_curve = self._io.read_bits_int_le(1) != 0
            self.frequency = self._io.read_bits_int_le(7)
            self.jitter_is_curve = self._io.read_bits_int_le(1) != 0
            self.jitter = self._io.read_bits_int_le(7)


        def _fetch_instances(self):
            pass


    class ColorEvent(KaitaiStruct):

        class ColorMode(IntEnum):
            add = 0
            half_add = 1
            grayscale_tint = 2
            dim_grayscale_tint = 3
            add_from_base = 4
            half_add_from_base = 5
            grayscale_tint_from_base = 6
            dim_grayscale_tint_from_base = 7
            reset = 8
            pulse_add_from_base = 9
            cancel = 11
            invert_add = 12
            three_quarters_add_from_base = 13
            reset_final = 15
        def __init__(self, _io, _parent=None, _root=None):
            super(P.ColorEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_u2le()
            self.duration = self._io.read_u2le()
            self.r_offset = self._io.read_u1()
            self.g_offset = self._io.read_u1()
            self.b_offset = self._io.read_u1()
            self.mode = KaitaiStream.resolve_enum(P.ColorEvent.ColorMode, self._io.read_u1())


        def _fetch_instances(self):
            pass


    class Curve(KaitaiStruct):
        def __init__(self, num_samples, _io, _parent=None, _root=None):
            super(P.Curve, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.num_samples = num_samples
            self._read()

        def _read(self):
            self.samples = []
            for i in range(self.num_samples):
                self.samples.append(self._io.read_u1())



        def _fetch_instances(self):
            pass
            for i in range(len(self.samples)):
                pass



    class Curves(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Curves, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_curves = self._io.read_u2le()
            if not self.num_curves <= 32:
                raise kaitaistruct.ValidationGreaterThanError(32, self.num_curves, self._io, u"/types/curves/seq/0")
            self.data_offset = self._io.read_u2le()
            _ = self.data_offset
            if not _ == 4 + self.num_curves:
                raise kaitaistruct.ValidationExprError(self.data_offset, self._io, u"/types/curves/seq/1")
            self.sample_counts = []
            for i in range(self.num_curves):
                self.sample_counts.append(self._io.read_u1())

            self.curves = []
            for i in range(self.num_curves):
                self.curves.append(P.Curve(self.sample_counts[i], self._io, self, self._root))

            self.unused = self._io.read_bytes_full()


        def _fetch_instances(self):
            pass
            for i in range(len(self.sample_counts)):
                pass

            for i in range(len(self.curves)):
                pass
                self.curves[i]._fetch_instances()



    class EffectDefinition(KaitaiStruct):

        class Anchor(IntEnum):
            none = 0
            global_position = 1
            anchor_locator = 2
            parent = 4

        class Distribution(IntEnum):
            volume = 0
            surface = 1
            corners = 2

        class Shape(IntEnum):
            sphere = 0
            box = 1
            cone = 2
            cylinder = 3
            disc = 4
            square = 5
            polygon = 6

        class TargetSpace(IntEnum):
            absolute = 0
            absolute_alt = 1
            global_point = 2
            target_locator = 3

        class VelocityMode(IntEnum):
            direction = 0
            inward = 1
            aim_point_a = 2
            aim_point_b = 3
            world = 4
        def __init__(self, _io, _parent=None, _root=None):
            super(P.EffectDefinition, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.texture_script = self._io.read_u1()
            self.texture_animation = self._io.read_u1()
            self.end_effect = self._io.read_u1()
            self.tick_effect = self._io.read_u1()
            self.anchor = KaitaiStream.resolve_enum(P.EffectDefinition.Anchor, self._io.read_bits_int_le(3))
            self.shape = KaitaiStream.resolve_enum(P.EffectDefinition.Shape, self._io.read_bits_int_le(3))
            self.target_space = KaitaiStream.resolve_enum(P.EffectDefinition.TargetSpace, self._io.read_bits_int_le(3))
            self.unk9 = self._io.read_bits_int_le(2)
            self.distribution = KaitaiStream.resolve_enum(P.EffectDefinition.Distribution, self._io.read_bits_int_le(2))
            self.velocity_mode = KaitaiStream.resolve_enum(P.EffectDefinition.VelocityMode, self._io.read_bits_int_le(3))
            self.streak = self._io.read_bits_int_le(1) != 0
            self.local_to_anchor = self._io.read_bits_int_le(1) != 0
            self.rotate_by_anchor = self._io.read_bits_int_le(1) != 0
            self.cull_below = self._io.read_bits_int_le(1) != 0
            self.reserved_flags = self._io.read_bits_int_le(6)
            if not self.reserved_flags == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved_flags, self._io, u"/types/effect_definition/seq/14")
            self.style = self._io.read_bits_int_le(6)
            self.center_curve = self._io.read_u1()
            self.extent_curve = self._io.read_u1()
            self.direction_curve = self._io.read_u1()
            self.direction_spread_curve = self._io.read_u1()
            self.speed_curve = self._io.read_u1()
            self.force_curve = self._io.read_u1()
            self.force_rate_curve = self._io.read_u1()
            self.target_curve = self._io.read_u1()
            self.target_spread_curve = self._io.read_u1()
            self.homing_curve = self._io.read_u1()
            self.mass_curve = self._io.read_u1()
            self.gravity_curve = self._io.read_u1()
            self.lifetime_curve = self._io.read_u1()
            self.count_curve = self._io.read_u1()
            self.interval_curve = self._io.read_u1()
            self.radius_curve = self._io.read_u1()
            self.center = P.Vector(self._io, self, self._root)
            self.extent = P.Vector(self._io, self, self._root)
            self.radius = P.Lerp(self._io, self, self._root)
            self.direction = P.Vector(self._io, self, self._root)
            self.direction_spread = P.Vector(self._io, self, self._root)
            self.force_min = P.Vector(self._io, self, self._root)
            self.force_max = P.Vector(self._io, self, self._root)
            self.force_rate_min = P.Vector(self._io, self, self._root)
            self.force_rate_max = P.Vector(self._io, self, self._root)
            self.target = P.Vector(self._io, self, self._root)
            self.target_spread = P.Vector(self._io, self, self._root)
            self.mass = P.Range(self._io, self, self._root)
            self.gravity = P.Range(self._io, self, self._root)
            self.speed = P.Range(self._io, self, self._root)
            self.homing = P.Range(self._io, self, self._root)
            self.lifetime = P.Range(self._io, self, self._root)
            self.count = P.Lerp(self._io, self, self._root)
            self.interval = P.Lerp(self._io, self, self._root)
            self.r_curve = self._io.read_u1()
            self.g_curve = self._io.read_u1()
            self.b_curve = self._io.read_u1()
            self.reserved = self._io.read_u1()
            if not self.reserved == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved, self._io, u"/types/effect_definition/seq/53")
            self.anchor_locator = self._io.read_u1()
            self.target_locator = self._io.read_u1()
            self.polygon_sides = self._io.read_u1()
            self.polygon_cycle = self._io.read_u1()


        def _fetch_instances(self):
            pass
            self.center._fetch_instances()
            self.extent._fetch_instances()
            self.radius._fetch_instances()
            self.direction._fetch_instances()
            self.direction_spread._fetch_instances()
            self.force_min._fetch_instances()
            self.force_max._fetch_instances()
            self.force_rate_min._fetch_instances()
            self.force_rate_max._fetch_instances()
            self.target._fetch_instances()
            self.target_spread._fetch_instances()
            self.mass._fetch_instances()
            self.gravity._fetch_instances()
            self.speed._fetch_instances()
            self.homing._fetch_instances()
            self.lifetime._fetch_instances()
            self.count._fetch_instances()
            self.interval._fetch_instances()


    class EffectDefinitions(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.EffectDefinitions, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_definitions = self._io.read_u4le()
            self.definitions = []
            for i in range(self.num_definitions):
                self.definitions.append(P.EffectDefinition(self._io, self, self._root))

            self.unused = self._io.read_bytes_full()


        def _fetch_instances(self):
            pass
            for i in range(len(self.definitions)):
                pass
                self.definitions[i]._fetch_instances()



    class EffectLocators(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.EffectLocators, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.locators = []
            i = 0
            while not self._io.is_eof():
                self.locators.append(P.Locator(self._io, self, self._root))
                i += 1



        def _fetch_instances(self):
            pass
            for i in range(len(self.locators)):
                pass
                self.locators[i]._fetch_instances()



    class EffectScripts(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.EffectScripts, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.ops = []
            i = 0
            while True:
                _ = P.Op(self._io, self, self._root)
                self.ops.append(_)
                if  ((_.opcode == P.Op.Opcode.end) and ( ((self._io.size() - self._io.pos() < 3) or ( ((self._io.size() - self._io.pos() == 3) and (_.next_byte != int(P.Op.Opcode.end))) )) )) :
                    break
                i += 1
            self.padding = self._io.read_bytes_full()


        def _fetch_instances(self):
            pass
            for i in range(len(self.ops)):
                pass
                self.ops[i]._fetch_instances()



    class EffectSettings(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.EffectSettings, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.gravity = P.Vector(self._io, self, self._root)
            self.drag = P.Lerp(self._io, self, self._root)
            self.definition_count = self._io.read_u1()
            self.reserved = self._io.read_u1()
            if not self.reserved == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved, self._io, u"/types/effect_settings/seq/3")
            self.gravity_curve = self._io.read_u1()
            self.drag_curve = self._io.read_u1()
            self.stage_count = self._io.read_u1()
            self.locator_count = self._io.read_u1()
            self.timeline_ids = []
            for i in range((4 if self._io.size() >= 26 else 2)):
                self.timeline_ids.append(self._io.read_u1())

            self.unused = self._io.read_bytes_full()


        def _fetch_instances(self):
            pass
            self.gravity._fetch_instances()
            self.drag._fetch_instances()
            for i in range(len(self.timeline_ids)):
                pass



    class EffectTimeline(KaitaiStruct):
        def __init__(self, start, _io, _parent=None, _root=None):
            super(P.EffectTimeline, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.start = start
            self._read()

        def _read(self):
            pass


        def _fetch_instances(self):
            pass
            _ = self.num_tracks
            if hasattr(self, '_m_num_tracks'):
                pass

            _ = self.tracks
            if hasattr(self, '_m_tracks'):
                pass
                for i in range(len(self._m_tracks)):
                    pass
                    self._m_tracks[i]._fetch_instances()



        @property
        def num_tracks(self):
            if hasattr(self, '_m_num_tracks'):
                return self._m_num_tracks

            _pos = self._io.pos()
            self._io.seek(self.start)
            self._m_num_tracks = self._io.read_u4le()
            self._io.seek(_pos)
            return getattr(self, '_m_num_tracks', None)

        @property
        def tracks(self):
            if hasattr(self, '_m_tracks'):
                return self._m_tracks

            _pos = self._io.pos()
            self._io.seek(self.start + 4)
            self._m_tracks = []
            for i in range(self.num_tracks):
                self._m_tracks.append(P.Track(self._io, self, self._root))

            self._io.seek(_pos)
            return getattr(self, '_m_tracks', None)


    class EffectTimelines(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.EffectTimelines, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_timelines = self._io.read_u4le()
            self.timeline_offsets = []
            for i in range(self.num_timelines):
                self.timeline_offsets.append(self._io.read_u2le())

            self.unused = self._io.read_bytes((4 - self._io.pos() % 4) % 4)


        def _fetch_instances(self):
            pass
            for i in range(len(self.timeline_offsets)):
                pass

            _ = self.timelines
            if hasattr(self, '_m_timelines'):
                pass
                for i in range(len(self._m_timelines)):
                    pass
                    self._m_timelines[i]._fetch_instances()



        @property
        def timelines(self):
            if hasattr(self, '_m_timelines'):
                return self._m_timelines

            self._m_timelines = []
            for i in range(self.num_timelines):
                self._m_timelines.append(P.EffectTimeline(self.timeline_offsets[i], self._io, self, self._root))

            return getattr(self, '_m_timelines', None)


    class ImpactEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.ImpactEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.timelines = []
            for i in range(7):
                self.timelines.append(self._io.read_u1())

            self.frame = self._io.read_u1()
            self.delay = self._io.read_u1()
            self.unused = self._io.read_bytes(3)


        def _fetch_instances(self):
            pass
            for i in range(len(self.timelines)):
                pass



    class JumpIfParticleCountEquals(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.JumpIfParticleCountEquals, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.count = self._io.read_u1()
            self.target = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class JumpIfVarEquals(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.JumpIfVarEquals, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.var = self._io.read_u1()
            self.value = self._io.read_u2le()
            self.target = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class JumpTarget(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.JumpTarget, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.target = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class Keyframe(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Keyframe, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frames = self._io.read_u1()
            self.value = self._io.read_u1()


        def _fetch_instances(self):
            pass


    class Lerp(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Lerp, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.start = self._io.read_s2le()
            self.end = self._io.read_s2le()


        def _fetch_instances(self):
            pass


    class Locator(KaitaiStruct):

        class ActorRef(IntEnum):
            fixed = 0
            source = 1
            target = 2

        class Ease(IntEnum):
            linear = 0
            smooth = 1
            curve = 2

        class MotionKind(IntEnum):
            none = 0
            line = 1
            spline = 2

        class Orientation(IntEnum):
            none = 0
            anchor_yaw = 1
            look_at_anchor = 2
            look_at_target = 3
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Locator, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.transform = self._io.read_bits_int_le(1) != 0
            self.attached = self._io.read_bits_int_le(1) != 0
            self.inherit_bone = self._io.read_bits_int_le(1) != 0
            self.anchor_source = KaitaiStream.resolve_enum(P.Locator.ActorRef, self._io.read_bits_int_le(2))
            self.follow_anchor = self._io.read_bits_int_le(1) != 0
            self.absolute_position = self._io.read_bits_int_le(1) != 0
            self.has_target = self._io.read_bits_int_le(1) != 0
            self.follow_target = self._io.read_bits_int_le(1) != 0
            self.inherit_target_bone = self._io.read_bits_int_le(1) != 0
            self.target_source = KaitaiStream.resolve_enum(P.Locator.ActorRef, self._io.read_bits_int_le(2))
            self.motion = KaitaiStream.resolve_enum(P.Locator.MotionKind, self._io.read_bits_int_le(2))
            self.orientation = KaitaiStream.resolve_enum(P.Locator.Orientation, self._io.read_bits_int_le(2))
            self.anchor_actor = self._io.read_u1()
            self.anchor_bone = self._io.read_u1()
            self.translation_curve = self._io.read_u1()
            self.motion_curve = self._io.read_u1()
            self.rotation_curve = self._io.read_u1()
            self.scale_curve = self._io.read_u1()
            self.rotation_x = self._io.read_s2le()
            self.target_actor = self._io.read_bits_int_le(5)
            self.ease = KaitaiStream.resolve_enum(P.Locator.Ease, self._io.read_bits_int_le(2))
            self.reverse = self._io.read_bits_int_le(1) != 0
            self.target_bone = self._io.read_bits_int_le(8)
            self.rotation_y = self._io.read_s2le()
            self.last_frame = self._io.read_bits_int_le(8)
            self.control_radius = self._io.read_bits_int_le(4)
            self.control_radius_jitter = self._io.read_bits_int_le(4)
            self.rotation_z = self._io.read_s2le()
            self.control_angle = self._io.read_bits_int_le(4)
            self.control_angle_jitter = self._io.read_bits_int_le(4)
            self.control0_along = self._io.read_bits_int_le(4)
            self.control1_along = self._io.read_bits_int_le(4)
            self.rotation_rate = P.Vector(self._io, self, self._root)
            self.translation = P.Vector(self._io, self, self._root)
            self.scale = P.Vector(self._io, self, self._root)


        def _fetch_instances(self):
            pass
            self.rotation_rate._fetch_instances()
            self.translation._fetch_instances()
            self.scale._fetch_instances()


    class NoOperand(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.NoOperand, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            pass


        def _fetch_instances(self):
            pass


    class Op(KaitaiStruct):

        class Opcode(IntEnum):
            yield_jump = 0
            jump = 1
            spawn_child = 2
            end = 3
            set_unused_global = 4
            start_renderer = 5
            jump_if_no_renderers = 6
            load_timeline_and_restart = 7
            jump_if_mode_zero = 8
            update_renderers = 11
            update_locators = 12
            set_locator_y = 13
            init_locators = 14
            set_var3_from_mode = 15
            set_var = 16
            jump_if_var_equals = 17
            jump_if_particle_count_equals = 22
            spawn_particles = 32
            update_particles = 33
            set_physics = 34
            signal_source_actor = 35
            reset_mode = 36
            nop = 40
            load_timeline_from_var = 41
            update_tracks = 42
            jump_if_tracks_done = 43
            free_tracks = 44
            set_definition_colors = 45
            set_preset_colors_2 = 46
            signal_parent_done = 47
            set_preset_colors_5 = 48
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Op, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.opcode = KaitaiStream.resolve_enum(P.Op.Opcode, self._io.read_u1())
            _on = self.opcode
            if _on == P.Op.Opcode.jump:
                pass
                self.operands = P.JumpTarget(self._io, self, self._root)
            elif _on == P.Op.Opcode.jump_if_mode_zero:
                pass
                self.operands = P.JumpTarget(self._io, self, self._root)
            elif _on == P.Op.Opcode.jump_if_no_renderers:
                pass
                self.operands = P.JumpTarget(self._io, self, self._root)
            elif _on == P.Op.Opcode.jump_if_particle_count_equals:
                pass
                self.operands = P.JumpIfParticleCountEquals(self._io, self, self._root)
            elif _on == P.Op.Opcode.jump_if_tracks_done:
                pass
                self.operands = P.JumpTarget(self._io, self, self._root)
            elif _on == P.Op.Opcode.jump_if_var_equals:
                pass
                self.operands = P.JumpIfVarEquals(self._io, self, self._root)
            elif _on == P.Op.Opcode.load_timeline_and_restart:
                pass
                self.operands = P.TimelineOperand(self._io, self, self._root)
            elif _on == P.Op.Opcode.load_timeline_from_var:
                pass
                self.operands = P.VarOperand(self._io, self, self._root)
            elif _on == P.Op.Opcode.set_definition_colors:
                pass
                self.operands = P.SetDefinitionColors(self._io, self, self._root)
            elif _on == P.Op.Opcode.set_unused_global:
                pass
                self.operands = P.UnusedGlobalOperand(self._io, self, self._root)
            elif _on == P.Op.Opcode.set_var:
                pass
                self.operands = P.SetVar(self._io, self, self._root)
            elif _on == P.Op.Opcode.spawn_child:
                pass
                self.operands = P.JumpTarget(self._io, self, self._root)
            elif _on == P.Op.Opcode.spawn_particles:
                pass
                self.operands = P.VarOperand(self._io, self, self._root)
            elif _on == P.Op.Opcode.start_renderer:
                pass
                self.operands = P.StartRenderer(self._io, self, self._root)
            elif _on == P.Op.Opcode.update_tracks:
                pass
                self.operands = P.UpdateTracks(self._io, self, self._root)
            elif _on == P.Op.Opcode.yield_jump:
                pass
                self.operands = P.JumpTarget(self._io, self, self._root)


        def _fetch_instances(self):
            pass
            _on = self.opcode
            if _on == P.Op.Opcode.jump:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.jump_if_mode_zero:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.jump_if_no_renderers:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.jump_if_particle_count_equals:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.jump_if_tracks_done:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.jump_if_var_equals:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.load_timeline_and_restart:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.load_timeline_from_var:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.set_definition_colors:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.set_unused_global:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.set_var:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.spawn_child:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.spawn_particles:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.start_renderer:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.update_tracks:
                pass
                self.operands._fetch_instances()
            elif _on == P.Op.Opcode.yield_jump:
                pass
                self.operands._fetch_instances()
            _ = self.next_byte
            if hasattr(self, '_m_next_byte'):
                pass


        @property
        def next_byte(self):
            if hasattr(self, '_m_next_byte'):
                return self._m_next_byte

            _pos = self._io.pos()
            self._io.seek(self._io.pos())
            self._m_next_byte = self._io.read_u1()
            self._io.seek(_pos)
            return getattr(self, '_m_next_byte', None)


    class ParticleEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.ParticleEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(8)
            self.duration = self._io.read_bits_int_le(8)
            self.depth_mode = self._io.read_bits_int_le(4)
            self.particle_index = self._io.read_bits_int_le(6)
            self.scale = self._io.read_bits_int_le(6)


        def _fetch_instances(self):
            pass


    class Range(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Range, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.min = P.Lerp(self._io, self, self._root)
            self.max = P.Lerp(self._io, self, self._root)


        def _fetch_instances(self):
            pass
            self.min._fetch_instances()
            self.max._fetch_instances()


    class RawBody(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.RawBody, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.data = self._io.read_bytes_full()


        def _fetch_instances(self):
            pass


    class RawEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.RawEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.data = self._io.read_u4le()


        def _fetch_instances(self):
            pass


    class RenderEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.RenderEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.lifetime = self._io.read_bits_int_le(9)
            self.renderer = self._io.read_bits_int_le(3)
            self.definition = self._io.read_bits_int_le(6)
            self.unk27 = self._io.read_bits_int_le(5)
            self.param = self._io.read_u2le()
            self.unused = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class SampleStream(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SampleStream, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.magic = self._io.read_bytes(4)
            if not self.magic == b"\x41\x4B\x41\x4F":
                raise kaitaistruct.ValidationNotEqualError(b"\x41\x4B\x41\x4F", self.magic, self._io, u"/types/sample_stream/seq/0")
            self.reserved0 = []
            for i in range(3):
                self.reserved0.append(self._io.read_u4le())
                if not self.reserved0[i] == 0:
                    raise kaitaistruct.ValidationNotEqualError(0, self.reserved0[i], self._io, u"/types/sample_stream/seq/1")

            self.data_size = self._io.read_u4le()
            self.loop_offset = self._io.read_u4le()
            self.stereo = self._io.read_bits_int_le(1) != 0
            self.loop = self._io.read_bits_int_le(1) != 0
            self.reserved_flags = self._io.read_bits_int_le(30)
            if not self.reserved_flags == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved_flags, self._io, u"/types/sample_stream/seq/6")
            self.sample_rate = self._io.read_u4le()
            self.unknown = self._io.read_u4le()
            self.reserved1 = []
            for i in range(7):
                self.reserved1.append(self._io.read_u4le())
                if not self.reserved1[i] == 0:
                    raise kaitaistruct.ValidationNotEqualError(0, self.reserved1[i], self._io, u"/types/sample_stream/seq/9")

            self.data = self._io.read_bytes_full()


        def _fetch_instances(self):
            pass
            for i in range(len(self.reserved0)):
                pass

            for i in range(len(self.reserved1)):
                pass



    class SetDefinitionColors(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SetDefinitionColors, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.definition = self._io.read_bits_int_le(6)
            self.r_curve = self._io.read_bits_int_le(6)
            self.g_curve = self._io.read_bits_int_le(6)
            self.b_curve = self._io.read_bits_int_le(6)


        def _fetch_instances(self):
            pass


    class SetFrame(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SetFrame, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame_index = self._io.read_bits_int_le(16)
            self.duration = self._io.read_bits_int_le(8)
            self.draw_mode = self._io.read_bits_int_le(4)


        def _fetch_instances(self):
            pass


    class SetOffset(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SetOffset, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.x = self._io.read_bits_int_le(14)
            self.y = self._io.read_bits_int_le(14)


        def _fetch_instances(self):
            pass


    class SetVar(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SetVar, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.var = self._io.read_u1()
            self.value = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class SfxBank(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SfxBank, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_sfx = self._io.read_u4le()
            self.sfx_offsets = []
            for i in range(self.num_sfx):
                self.sfx_offsets.append(self._io.read_u4le())

            self.sfx = []
            for i in range(self.num_sfx - 1):
                self.sfx.append(P.AkaoSfx((self.sfx_offsets[i + 2] - self.sfx_offsets[i + 1] if i + 2 < self.num_sfx else self._io.size() - self.sfx_offsets[i + 1]), self._io, self, self._root))



        def _fetch_instances(self):
            pass
            for i in range(len(self.sfx_offsets)):
                pass

            for i in range(len(self.sfx)):
                pass
                self.sfx[i]._fetch_instances()



    class SoundEvent(KaitaiStruct):

        class Source(IntEnum):
            global_sfx = 0
            effect_sfx = 1
            sample_stream = 2
            effect_sfx_alias = 3
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SoundEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.sound_id = self._io.read_bits_int_le(9)
            self.source = KaitaiStream.resolve_enum(P.SoundEvent.Source, self._io.read_bits_int_le(2))
            self.positional = self._io.read_bits_int_le(2)
            self.anchor = self._io.read_bits_int_le(6)
            self.unk28 = self._io.read_bits_int_le(4)


        def _fetch_instances(self):
            pass


    class StartRenderer(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.StartRenderer, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.renderer = self._io.read_u1()
            self.param = self._io.read_u4le()


        def _fetch_instances(self):
            pass


    class TextureAnimation(KaitaiStruct):
        def __init__(self, start, end, _io, _parent=None, _root=None):
            super(P.TextureAnimation, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.start = start
            self.end = end
            self._read()

        def _read(self):
            pass


        def _fetch_instances(self):
            pass
            _ = self.frames
            if hasattr(self, '_m_frames'):
                pass
                for i in range(len(self._m_frames)):
                    pass
                    self._m_frames[i]._fetch_instances()



        @property
        def frames(self):
            if hasattr(self, '_m_frames'):
                return self._m_frames

            _pos = self._io.pos()
            self._io.seek(self.start)
            self._m_frames = []
            for i in range((self.end - self.start) // 4):
                self._m_frames.append(P.TextureFrame(self._io, self, self._root))

            self._io.seek(_pos)
            return getattr(self, '_m_frames', None)


    class TextureAnimations(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TextureAnimations, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_animations = self._io.read_u2le()
            self.data_offset = self._io.read_u2le()
            self.animation_offsets = []
            for i in range(self.num_animations):
                self.animation_offsets.append(self._io.read_u4le())



        def _fetch_instances(self):
            pass
            for i in range(len(self.animation_offsets)):
                pass

            _ = self.animations
            if hasattr(self, '_m_animations'):
                pass
                for i in range(len(self._m_animations)):
                    pass
                    self._m_animations[i]._fetch_instances()


            _ = self.rects
            if hasattr(self, '_m_rects'):
                pass
                for i in range(len(self._m_rects)):
                    pass
                    self._m_rects[i]._fetch_instances()



        @property
        def animations(self):
            if hasattr(self, '_m_animations'):
                return self._m_animations

            self._m_animations = []
            for i in range(self.num_animations):
                self._m_animations.append(P.TextureAnimation(self.animation_offsets[i], (self.animation_offsets[i + 1] if i + 1 < self.num_animations else self.data_offset), self._io, self, self._root))

            return getattr(self, '_m_animations', None)

        @property
        def rects(self):
            if hasattr(self, '_m_rects'):
                return self._m_rects

            _pos = self._io.pos()
            self._io.seek(self.data_offset)
            self._m_rects = []
            i = 0
            while not self._io.is_eof():
                self._m_rects.append(P.TextureRect(self._io, self, self._root))
                i += 1

            self._io.seek(_pos)
            return getattr(self, '_m_rects', None)


    class TextureFrame(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TextureFrame, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_rects = self._io.read_u2le()
            self.first_rect = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class TextureRect(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TextureRect, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.clut_x = self._io.read_bits_int_le(6)
            self.clut_y = self._io.read_bits_int_le(9)
            self.semi_transparent = self._io.read_bits_int_le(1) != 0
            self.tpage_x = self._io.read_bits_int_le(4)
            self.tpage_y = self._io.read_bits_int_le(1) != 0
            self.tpage_abr = self._io.read_bits_int_le(2)
            self.tpage_tp = self._io.read_bits_int_le(2)
            self.tpage_dtd = self._io.read_bits_int_le(1) != 0
            self.tpage_dfe = self._io.read_bits_int_le(1) != 0
            self.reserved = self._io.read_bits_int_le(5)
            if not self.reserved == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved, self._io, u"/types/texture_rect/seq/9")
            self.u = self._io.read_u1()
            self.v = self._io.read_u1()
            self.w = self._io.read_u1()
            self.h = self._io.read_u1()
            self.x0 = self._io.read_s2le()
            self.y0 = self._io.read_s2le()
            self.x1 = self._io.read_s2le()
            self.y1 = self._io.read_s2le()
            self.x2 = self._io.read_s2le()
            self.y2 = self._io.read_s2le()
            self.x3 = self._io.read_s2le()
            self.y3 = self._io.read_s2le()


        def _fetch_instances(self):
            pass


    class TextureScript(KaitaiStruct):
        def __init__(self, start, _io, _parent=None, _root=None):
            super(P.TextureScript, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.start = start
            self._read()

        def _read(self):
            pass


        def _fetch_instances(self):
            pass
            _ = self.commands
            if hasattr(self, '_m_commands'):
                pass
                for i in range(len(self._m_commands)):
                    pass
                    self._m_commands[i]._fetch_instances()



        @property
        def commands(self):
            if hasattr(self, '_m_commands'):
                return self._m_commands

            _pos = self._io.pos()
            self._io.seek(self.start)
            self._m_commands = []
            i = 0
            while True:
                _ = P.TextureScriptCommand(self._io, self, self._root)
                self._m_commands.append(_)
                if  ((_.op == P.TextureScriptCommand.ScriptOp.loop) or (_.op == P.TextureScriptCommand.ScriptOp.stop)) :
                    break
                i += 1
            self._io.seek(_pos)
            return getattr(self, '_m_commands', None)


    class TextureScriptCommand(KaitaiStruct):

        class ScriptOp(IntEnum):
            set_frame = 0
            set_offset = 1
            loop = 2
            stop = 3
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TextureScriptCommand, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            _on = self.op
            if _on == P.TextureScriptCommand.ScriptOp.set_frame:
                pass
                self._raw_body = self._io.read_bytes(4)
                _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                self.body = P.SetFrame(_io__raw_body, self, self._root)
            elif _on == P.TextureScriptCommand.ScriptOp.set_offset:
                pass
                self._raw_body = self._io.read_bytes(4)
                _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                self.body = P.SetOffset(_io__raw_body, self, self._root)
            else:
                pass
                self._raw_body = self._io.read_bytes(4)
                _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                self.body = P.NoOperand(_io__raw_body, self, self._root)


        def _fetch_instances(self):
            pass
            _on = self.op
            if _on == P.TextureScriptCommand.ScriptOp.set_frame:
                pass
                self.body._fetch_instances()
            elif _on == P.TextureScriptCommand.ScriptOp.set_offset:
                pass
                self.body._fetch_instances()
            else:
                pass
                self.body._fetch_instances()
            _ = self.op_byte
            if hasattr(self, '_m_op_byte'):
                pass


        @property
        def op(self):
            if hasattr(self, '_m_op'):
                return self._m_op

            self._m_op = KaitaiStream.resolve_enum(P.TextureScriptCommand.ScriptOp, self.op_byte >> 4)
            return getattr(self, '_m_op', None)

        @property
        def op_byte(self):
            if hasattr(self, '_m_op_byte'):
                return self._m_op_byte

            _pos = self._io.pos()
            self._io.seek(self._io.pos() + 3)
            self._m_op_byte = self._io.read_u1()
            self._io.seek(_pos)
            return getattr(self, '_m_op_byte', None)


    class TextureScripts(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TextureScripts, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_scripts = self._io.read_u4le()
            self.script_offsets = []
            for i in range(self.num_scripts):
                self.script_offsets.append(self._io.read_u2le())

            self.padding = self._io.read_bytes((4 - self._io.pos() % 4) % 4)
            _ = self.padding
            if not  ((len(_) == 0) or ( ((KaitaiStream.byte_array_index(_, 0) == 0) and (KaitaiStream.byte_array_index(_, 1) == 0)) )) :
                raise kaitaistruct.ValidationExprError(self.padding, self._io, u"/types/texture_scripts/seq/2")


        def _fetch_instances(self):
            pass
            for i in range(len(self.script_offsets)):
                pass

            _ = self.scripts
            if hasattr(self, '_m_scripts'):
                pass
                for i in range(len(self._m_scripts)):
                    pass
                    self._m_scripts[i]._fetch_instances()



        @property
        def scripts(self):
            if hasattr(self, '_m_scripts'):
                return self._m_scripts

            self._m_scripts = []
            for i in range(self.num_scripts):
                self._m_scripts.append(P.TextureScript(self.script_offsets[i], self._io, self, self._root))

            return getattr(self, '_m_scripts', None)


    class TimelineOperand(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TimelineOperand, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.timeline = self._io.read_u1()


        def _fetch_instances(self):
            pass


    class Track(KaitaiStruct):

        class TrackType(IntEnum):
            particle = 1
            sound = 2
            impact = 3
            render = 4
            vibration = 5
            source_actor_color = 6
            target_actor_color = 7
            other_actor_color = 8
            scene_color = 9
            background_color = 10
            type11 = 11
            actor_command = 12
            camera_shake = 13
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Track, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.type = KaitaiStream.resolve_enum(P.Track.TrackType, self._io.read_u1())
            self.num_events = self._io.read_u1()
            self.events_offset = self._io.read_u2le()


        def _fetch_instances(self):
            pass
            _ = self.events
            if hasattr(self, '_m_events'):
                pass
                for i in range(len(self._m_events)):
                    pass
                    _on = self.type
                    if _on == P.Track.TrackType.actor_command:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.background_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.camera_shake:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.impact:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.other_actor_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.particle:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.render:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.scene_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.sound:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.source_actor_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.target_actor_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.type11:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.vibration:
                        pass
                        self._m_events[i]._fetch_instances()



        @property
        def events(self):
            if hasattr(self, '_m_events'):
                return self._m_events

            _pos = self._io.pos()
            self._io.seek(self.events_offset)
            self._m_events = []
            for i in range(self.num_events):
                _on = self.type
                if _on == P.Track.TrackType.actor_command:
                    pass
                    self._m_events.append(P.ActorCommandEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.background_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.camera_shake:
                    pass
                    self._m_events.append(P.CameraShakeEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.impact:
                    pass
                    self._m_events.append(P.ImpactEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.other_actor_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.particle:
                    pass
                    self._m_events.append(P.ParticleEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.render:
                    pass
                    self._m_events.append(P.RenderEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.scene_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.sound:
                    pass
                    self._m_events.append(P.SoundEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.source_actor_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.target_actor_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.type11:
                    pass
                    self._m_events.append(P.RawEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.vibration:
                    pass
                    self._m_events.append(P.VibrationEvent(self._io, self, self._root))

            self._io.seek(_pos)
            return getattr(self, '_m_events', None)


    class UnusedGlobalOperand(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.UnusedGlobalOperand, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.value = self._io.read_u1()
            if not self.value == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.value, self._io, u"/types/unused_global_operand/seq/0")


        def _fetch_instances(self):
            pass


    class UpdateTracks(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.UpdateTracks, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.child_entry = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class VarOperand(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.VarOperand, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.var = self._io.read_u1()


        def _fetch_instances(self):
            pass


    class Vector(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Vector, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.x = P.Lerp(self._io, self, self._root)
            self.y = P.Lerp(self._io, self, self._root)
            self.z = P.Lerp(self._io, self, self._root)


        def _fetch_instances(self):
            pass
            self.x._fetch_instances()
            self.y._fetch_instances()
            self.z._fetch_instances()


    class VibrationEvent(KaitaiStruct):

        class Condition(IntEnum):
            always = 0
            source_is_player = 1
            target_is_player = 2
            any_target_is_player = 3
        def __init__(self, _io, _parent=None, _root=None):
            super(P.VibrationEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.pattern = self._io.read_bits_int_le(5)
            self.condition = KaitaiStream.resolve_enum(P.VibrationEvent.Condition, self._io.read_bits_int_le(2))
            self.unused = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class VibrationPattern(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.VibrationPattern, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.large_motor_offset = self._io.read_u1()
            self.small_motor = []
            i = 0
            while True:
                _ = P.Keyframe(self._io, self, self._root)
                self.small_motor.append(_)
                if _.frames == 0:
                    break
                i += 1
            self.large_motor = []
            i = 0
            while True:
                _ = P.Keyframe(self._io, self, self._root)
                self.large_motor.append(_)
                if _.frames == 0:
                    break
                i += 1
            self.unused = self._io.read_bytes((4 - self._io.pos() % 4) % 4)


        def _fetch_instances(self):
            pass
            for i in range(len(self.small_motor)):
                pass
                self.small_motor[i]._fetch_instances()

            for i in range(len(self.large_motor)):
                pass
                self.large_motor[i]._fetch_instances()



    class VibrationPatterns(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.VibrationPatterns, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_patterns = self._io.read_u4le()
            self.offsets = []
            for i in range(self.num_patterns):
                self.offsets.append(self._io.read_u2le())

            self.unused = self._io.read_bytes((4 - self._io.pos() % 4) % 4)
            self.patterns = []
            for i in range(self.num_patterns):
                self.patterns.append(P.VibrationPattern(self._io, self, self._root))



        def _fetch_instances(self):
            pass
            for i in range(len(self.offsets)):
                pass

            for i in range(len(self.patterns)):
                pass
                self.patterns[i]._fetch_instances()




