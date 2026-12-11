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
    1: texture_animations
    2: texture_scripts
    3: effect_scripts
    4: curves
    5: effect_definitions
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
            'block_type::texture_animations': texture_animations
            'block_type::texture_scripts': texture_scripts
            'block_type::effect_scripts': effect_scripts
            'block_type::curves': curves
            'block_type::effect_definitions': effect_definitions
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

  texture_animations:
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

  effect_definitions:
    seq:
      - id: num_definitions
        type: u4
      - id: definitions
        type: effect_definition
        repeat: expr
        repeat-expr: num_definitions

  effect_definition:
    seq:
      - id: texture_script
        type: u1
      - id: texture_animation
        type: u1
      - id: end_effect
        type: u1
      - id: tick_effect
        type: u1
      - id: anchor
        type: b3
        enum: anchor
      - id: shape
        type: b3
        enum: shape
      - id: target_space
        type: b3
        enum: target_space
      - id: unk9
        type: b2
      - id: distribution
        type: b2
        enum: distribution
      - id: velocity_mode
        type: b3
        enum: velocity_mode
      - id: streak
        type: b1
      - id: local_to_anchor
        type: b1
      - id: rotate_by_anchor
        type: b1
      - id: cull_behind
        type: b1
      - id: reserved_flags
        type: b6
        valid: 0
      - id: style
        type: b6
      - id: center_curve
        type: u1
      - id: extent_curve
        type: u1
      - id: direction_curve
        type: u1
      - id: direction_spread_curve
        type: u1
      - id: speed_curve
        type: u1
      - id: force_curve
        type: u1
      - id: force_rate_curve
        type: u1
      - id: target_curve
        type: u1
      - id: target_spread_curve
        type: u1
      - id: homing_curve
        type: u1
      - id: mass_curve
        type: u1
      - id: gravity_curve
        type: u1
      - id: lifetime_curve
        type: u1
      - id: count_curve
        type: u1
      - id: interval_curve
        type: u1
      - id: radius_curve
        type: u1
      - id: center
        type: vector
      - id: extent
        type: vector
      - id: radius
        type: lerp
      - id: direction
        type: vector
      - id: direction_spread
        type: vector
      - id: force_min
        type: vector
      - id: force_max
        type: vector
      - id: force_rate_min
        type: vector
      - id: force_rate_max
        type: vector
      - id: target
        type: vector
      - id: target_spread
        type: vector
      - id: mass
        type: range
      - id: gravity
        type: range
      - id: speed
        type: range
      - id: homing
        type: range
      - id: lifetime
        type: range
      - id: count
        type: lerp
      - id: interval
        type: lerp
      - id: r_curve
        type: u1
      - id: g_curve
        type: u1
      - id: b_curve
        type: u1
      - id: reserved
        type: u1
        valid: 0
      - id: anchor_slot
        type: u1
      - id: target_slot
        type: u1
      - id: polygon_sides
        type: u1
      - id: polygon_cycle
        type: u1
    enums:
      anchor:
        0: none
        1: global_position
        2: anchor_slot
        4: parent
      shape:
        0: sphere
        1: box
        2: cone
        3: cylinder
        4: disc
        5: square
        6: polygon
      target_space:
        0: absolute
        1: absolute_alt
        2: global_point
        3: target_slot
      distribution:
        0: volume
        1: surface
        2: corners
      velocity_mode:
        0: direction
        1: inward
        2: aim_point_a
        3: aim_point_b
        4: world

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
        

  lerp:
    seq:
      - id: start
        type: s2
      - id: end
        type: s2

  vector:
    seq:
      - id: x
        type: lerp
      - id: y
        type: lerp
      - id: z
        type: lerp

  range:
    seq:
      - id: min
        type: lerp
      - id: max
        type: lerp
