# .as<T> cast used to work around kaitai's naming lint warning.

meta:
  id: p
  file-extension: .P
  endian: le
  bit-endian: le

seq:
  - id: blocks
    type: block
    repeat: until
    repeat-until: _.size == 0

enums:
  block_type:
    0: end
    1: textures
    2: texture_scripts
    3: effect_scripts
    4: curves
    5: type5
    8: type8
    9: type9
    10: type10
    11: type11
    12: type12
    13: type13
    14: type14

types:
  block:
    seq:
      - id: size
        type: u2
      - id: type
        type: u2
        enum: block_type
      - id: body
        size: size - 4
        type:
          switch-on: type
          cases:
            'block_type::textures': textures
            'block_type::texture_scripts': texture_scripts
            'block_type::effect_scripts': effect_scripts
            'block_type::curves': curves
            'block_type::type5': type5_body
            'block_type::type8': raw_body
            'block_type::type9': raw_body
            'block_type::type10': raw_body
            'block_type::type11': type11_body
            'block_type::type12': raw_body
            'block_type::type13': raw_body
        if: size != 0

  raw_body:
    seq:
      - id: data
        size-eos: true

  textures:
    seq:
      - id: num_animations
        type: u2
      - id: data_offset
        type: u2
      - id: animation_offsets
        type: u4
        repeat: expr
        repeat-expr: num_animations.as<u2>
    instances:
      animations:
        type: >-
          texture_animation(animation_offsets[_index],
          _index + 1 < num_animations ? animation_offsets[_index + 1] : data_offset)
        repeat: expr
        repeat-expr: num_animations.as<u2>
      rects:
        pos: data_offset
        type: texture_rect
        repeat: eos

  texture_animation:
    params:
      - id: start
        type: u4
      - id: end
        type: u4
    instances:
      frames:
        pos: start
        type: texture_frame
        repeat: expr
        repeat-expr: (end - start) / 4

  texture_frame:
    seq:
      - id: num_rects
        type: u2
      - id: first_rect
        type: u2
        
  texture_rect:
    seq:
      - id: clut_x
        type: b6
      - id: clut_y
        type: b10
      - id: tpage_x
        type: b4
      - id: tpage_y
        type: b1
      - id: tpage_abr
        type: b2
      - id: tpage_tp
        type: b2
      - id: tpage_dtd
        type: b1
      - id: tpage_dfe
        type: b1
      - id: reserved
        type: b5
        valid: 0
      - id: u
        type: u1
      - id: v
        type: u1
      - id: w
        type: u1
      - id: h
        type: u1
      - id: x0
        type: s2
      - id: y0
        type: s2
      - id: x1
        type: s2
      - id: y1
        type: s2
      - id: x2
        type: s2
      - id: y2
        type: s2
      - id: x3
        type: s2
      - id: y3
        type: s2
        
  texture_scripts:
    seq:
      - id: num_scripts
        type: u4
      - id: script_offsets
        type: u2
        repeat: expr
        repeat-expr: num_scripts.as<u4>
    instances:
      scripts:
        type: texture_script(script_offsets[_index])
        repeat: expr
        repeat-expr: num_scripts.as<u4>

  texture_script:
    params:
      - id: start
        type: u4
    instances:
      commands:
        pos: start
        type: texture_script_command
        repeat: until
        repeat-until: >-
          _.op == texture_script_command::script_op::loop
          or _.op == texture_script_command::script_op::stop

  texture_script_command:
    seq:
      - id: body
        size: 4
        type:
          switch-on: op
          cases:
            'script_op::set_frame': set_frame
            'script_op::set_offset': set_offset
            _: no_operand
    instances:
      op_byte:
        pos: _io.pos + 3
        type: u1
      op:
        value: op_byte >> 4
        enum: script_op
    enums:
      script_op:
        0: set_frame
        1: set_offset
        2: loop # restart the script from its first command
        3: stop # hold the current frame

  set_frame:
    seq:
      - id: frame_index
        type: b16
      - id: duration
        type: b8
      - id: draw_mode
        type: b4

  set_offset:
    seq:
      - id: x
        type: b14
      - id: y
        type: b14

  no_operand:
    seq: []

  effect_scripts:
    seq:
      - id: num_scripts
        type: u4
      - id: script_offsets
        type: u2
        repeat: expr
        repeat-expr: num_scripts.as<u4>
    instances:
      scripts:
        type: effect_script(script_offsets[_index])
        repeat: expr
        repeat-expr: num_scripts.as<u4>

  effect_script:
    params:
      - id: start
        type: u4
    instances:
      num_tracks:
        pos: start
        type: u4
      tracks:
        pos: start + 4
        type: track
        repeat: expr
        repeat-expr: num_tracks

  track:
    seq:
      - id: type
        type: u1
        enum: track_type
      - id: num_events
        type: u1
      - id: events_offset
        type: u2
    instances:
      events:
        pos: events_offset
        repeat: expr
        repeat-expr: num_events
        type:
          switch-on: type
          cases:
            'track_type::particle': particle_event
            'track_type::sound': sound_event
            'track_type::impact': impact_event
            'track_type::render': render_event
            'track_type::vibration': vibration_event
            'track_type::source_actor_color': color_event
            'track_type::target_actor_color': color_event
            'track_type::other_actor_color': color_event
            'track_type::scene_color': color_event
            'track_type::background_color': color_event
            'track_type::type11': raw_event
            'track_type::actor_command': actor_command_event
            'track_type::camera_shake': camera_shake_event
    enums:
      track_type:
        1: particle
        2: sound
        3: impact
        4: render
        5: vibration
        6: source_actor_color
        7: target_actor_color
        8: other_actor_color
        9: scene_color
        10: background_color
        11: type11
        12: actor_command
        13: camera_shake

  particle_event:
    seq:
      - id: frame
        type: b8
      - id: duration
        type: b8
      - id: depth_mode
        type: b4
      - id: particle_index
        type: b6
      - id: scale
        type: b6

  sound_event:
    seq:
      - id: frame
        type: b9
      - id: sound_id
        type: b9
      - id: source
        type: b2
        enum: source
      - id: positional
        type: b2
      - id: anchor
        type: b6
      - id: unk28
        type: b4
    enums:
      source:
        0: global_sfx
        1: effect_sfx
        2: cutscene
        3: effect_sfx_alias

  impact_event:
    seq:
      - id: scripts
        type: u1
        repeat: expr
        repeat-expr: 7
      - id: frame
        type: u1
      - id: delay
        type: u1
      - id: reserved
        size: 3
        doc: Never read by the game. Usually zero, but looks like some events have junk.

  render_event:
    seq:
      - id: frame
        type: b9
      - id: lifetime
        type: b9
      - id: renderer
        type: b3
      - id: definition
        type: b6
      - id: unk27
        type: b5
      - id: param
        type: u2

  vibration_event:
    seq:
      - id: frame
        type: b9
      - id: pattern
        type: b5
      - id: condition
        type: b2
        enum: condition
      - id: reserved
        type: u2
        doc: Never read by the game. Usually zero, but looks like some events have junk.
    enums:
      condition:
        0: always
        1: source_is_player
        2: target_is_player
        3: any_target_is_player

  color_event:
    seq:
      - id: frame
        type: u2
      - id: duration
        type: u2
      - id: r_offset
        type: u1
      - id: g_offset
        type: u1
      - id: b_offset
        type: u1
      - id: mode
        type: u1
        enum: color_mode
    enums:
      color_mode:
        0: add
        1: half_add
        2: grayscale_tint
        3: dim_grayscale_tint
        4: add_from_base
        5: half_add_from_base
        6: grayscale_tint_from_base
        7: dim_grayscale_tint_from_base
        8: reset
        9: pulse_add_from_base
        11: cancel
        12: invert_add
        13: three_quarters_add_from_base
        15: reset_final


  raw_event:
    seq:
      - id: data
        type: u4

  actor_command_event:
    seq:
      - id: frame
        type: b9
      - id: command
        type: b7
        enum: command
      - id: arg0
        type: u1
      - id: arg1
        type: u1
    enums:
      command:
        0: apply_target_effect
        1: apply_source_effect
        2: activate_map_tile
        3: start_trail
        4: stop_trails
        5: set_slot_flag
        6: pause_script
        7: freeze_cloudstone
        8: end_source_actor_loop
        9: reattach_slot
        10: set_weapon_glow
        11: play_actor_animation
        12: unlock_map_lock
        13: camera_look_at_slot
        14: camera_reset
        15: open_battle_ability_window

  camera_shake_event:
    seq:
      - id: frame
        type: b9
      - id: reserved0
        type: b7
        valid: 0
      - id: reserved1
        type: u2
        valid: 0
      - id: lateral
        type: b1
      - id: vertical
        type: b1
      - id: forward
        type: b1
      - id: roll
        type: b1
      - id: pattern
        type: b5
      - id: amplitude
        type: b7
      - id: frequency_is_curve
        type: b1
      - id: frequency
        type: b7
      - id: jitter_is_curve
        type: b1
      - id: jitter
        type: b7

  curves:
    seq:
      - id: num_curves
        type: u2
        valid:
          max: 32
      - id: data_offset
        type: u2
        valid:
          expr: _ == 4 + num_curves
      - id: sample_counts
        type: u1
        repeat: expr
        repeat-expr: num_curves.as<u2>
      - id: curves
        type: curve(sample_counts[_index])
        repeat: expr
        repeat-expr: num_curves.as<u2>
      - id: reserved
        size-eos: true
        doc: Padding - align4(align4(4 + num_curves) + sum(sample_counts)). Often junk.

  curve:
    params:
      - id: num_samples
        type: u4
    seq:
      - id: samples
        type: u1
        repeat: expr
        repeat-expr: num_samples

  type5_body:
    seq:
      - id: num_data
        type: u4
      - id: data
        type: func_800fa098_arg0
        repeat: expr
        repeat-expr: num_data
        
  func_800fa098_arg0:
    seq:
      - id: unk0
        type: u1
      - id: unk1
        type: u1
      - id: unk2
        type: u1
      - id: unk3
        type: u1
      - id: flags
        type: b26
      - id: transparency_curve
        type: b6
      - id: unk8
        type: u1
      - id: unk9
        type: u1
      - id: unka
        type: u1
      - id: unkb
        type: u1
      - id: unkc
        type: u1
      - id: unkd
        type: u1
      - id: unke
        type: u1
      - id: unkf
        type: u1
      - id: unk10
        type: u1
      - id: unk11
        type: u1
      - id: unk12
        type: u1
      - id: unk13
        type: u1
      - id: unk14
        type: u1
      - id: unk15
        type: u1
      - id: unk16
        type: u1
      - id: unk17
        type: u1
      - id: unk18
        type: array1d(6)
      - id: unk24
        type: array1d(6)
      - id: unk30
        type: array1d(2)
      - id: unk34
        type: array2d(8, 6)
      - id: unk94
        type: array2d(5, 4)
      - id: unkbc
        type: s4
      - id: unkc0
        type: array1d(2)
      - id: r_curve
        type: u1
      - id: g_curve
        type: u1
      - id: b_curve
        type: u1
      - id: reserved
        type: u1
        valid: 0
      - id: unkc8
        type: u1
      - id: unkc9
        type: u1
      - id: unkca
        type: u1
      - id: unkcb
        type: u1
        
  type11_body:
    seq:
      - id: num_offsets
        type: u4
      - id: offsets
        type: u2
        repeat: expr
        repeat-expr: num_offsets
      - id: data
        size-eos: true
        
  array1d:
    params:
      - id: num_value
        type: s4
    seq:
      - id: value
        type: s2
        repeat: expr
        repeat-expr: num_value

  array2d:
    params:
      - id: num_rows
        type: s4
      - id: cols
        type: s4
    seq:
      - id: rows
        type: array1d(cols)
        repeat: expr
        repeat-expr: num_rows
