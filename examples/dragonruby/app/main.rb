if GTK.platform?(:web)
  DR.dlopen "boot"
  DR.dlopen "canvas"
end
DR.dlopen "eclair"

ROUTE_VALUES = [
  :prefer_screen_reader,
  :screen_reader_only,
  :synthesizer_only,
  :off
]

INSTRUCTIONS = 'Press Enter to speak text. Press down to change text and options.'

HIGHLIGHTED_TEXT_COLOR = { r: 84, g: 107, b: 207}

ROW_MARGIN = 40

module Main
  def colorForText(args, section)
    if args.state.selection == section
      return HIGHLIGHTED_TEXT_COLOR
    end

    return {}
  end

  def tick args
    # app state
    args.state.selection ||= 0
    args.state.textValue ||= "the brown fox"

    # eclair specific state (also managed by the game, but, you get it)
    args.state.routeValue ||= :prefer_screen_reader
    args.state.rateValue ||= 1.0
    args.state.volumeValue ||= 1.0

    args.state.lastReadout ||= ""
    args.state.readout ||= INSTRUCTIONS

    # rows
    configRows = [
      { label: INSTRUCTIONS },

      { label: "Text",    value: args.state.textValue,    instructions: "type to update value" },
      { label: "Route",   value: args.state.routeValue,   instructions: "press left or right to change",              leftright: true },
      { label: "Rate",    value: args.state.rateValue,    instructions: "press left to decrease, right to increase",  leftright: true },
      { label: "Volume",  value: args.state.volumeValue,  instructions: "press left to decrease, right to increase",  leftright: true },

      { label: "output", value: "#{FFI::Eclair.current_output}" },
      { label: "backend", value: "#{FFI::Eclair.backend_name}" },

      { label: "Readout: #{args.state.readout}" }
    ]

    # handle input
    if args.inputs.keyboard.key_up.enter
      args.state.readout = args.state.textValue
    end

    if args.inputs.keyboard.key_up.up and args.state.selection > 1
      args.state.selection -= 1

      selectedRow = configRows[args.state.selection]
      args.state.readout = "#{selectedRow.label}, current value: #{selectedRow.value}; #{selectedRow.instructions}"
    end

    if args.inputs.keyboard.key_up.down and args.state.selection < 6
      args.state.selection += 1

      selectedRow = configRows[args.state.selection]
      args.state.readout = "#{selectedRow.label}, current value: #{selectedRow.value}; #{selectedRow.instructions}"
    end

    # text row
    if args.state.selection == 1
      if args.inputs.keyboard.key_up.enter
        # do nothing, we're reading out the text
      elsif args.inputs.keyboard.key_up.backspace
        # remove last character
        if args.state.textValue.length > 0
          args.state.readout = args.state.textValue[-1]
          args.state.textValue = args.state.textValue[0...-1]
        end
      else
        char = args.inputs.keyboard.key_up.char

        if char && char.length == 1
          args.state.textValue += char
          args.state.readout = char
        end

        # if this is the space character, say space
        if char == " "
          args.state.readout = "space"
        end
      end
    end

    # route row
    if args.state.selection == 2
      route_index = ROUTE_VALUES.find_index { |route| route == args.state.routeValue }
      if args.inputs.keyboard.key_up.left and route_index > 0
        args.state.routeValue = ROUTE_VALUES[route_index - 1]
        FFI::Eclair.set_route(args.state.routeValue)

        args.state.readout = "#{args.state.routeValue}"
      end

      if args.inputs.keyboard.key_up.right and route_index < 3
        args.state.routeValue = ROUTE_VALUES[route_index + 1]
        FFI::Eclair.set_route(args.state.routeValue)

        args.state.readout = "#{args.state.routeValue}"
      end
    end

    # rate row
    if args.state.selection == 3
      if args.inputs.keyboard.key_up.left and args.state.rateValue > 0.5
        args.state.rateValue = (args.state.rateValue - 0.5).round(1)
        FFI::Eclair.set_rate(args.state.rateValue)

        args.state.readout = "#{args.state.rateValue}"
      end

      if args.inputs.keyboard.key_up.right and args.state.rateValue < 4
        args.state.rateValue = (args.state.rateValue + 0.5).round(1)
        FFI::Eclair.set_rate(args.state.rateValue)

        args.state.readout = "#{args.state.rateValue}"
      end
    end

    # volume row
    if args.state.selection == 4
      if args.inputs.keyboard.key_up.left and args.state.volumeValue > 0
        args.state.volumeValue = (args.state.volumeValue - 0.1).round(1)
        FFI::Eclair.set_volume(args.state.volumeValue)

        args.state.readout = "#{args.state.volumeValue}"
      end

      if args.inputs.keyboard.key_up.right and args.state.volumeValue < 1
        args.state.volumeValue = (args.state.volumeValue + 0.1).round(1)
        FFI::Eclair.set_volume(args.state.volumeValue)

        args.state.readout = "#{args.state.volumeValue}"
      end
    end

    # draw labels and values
    configRows.each_with_index do |row, rowIndex|
      if row.label == ""
        next
      end

      args.outputs.labels << {
        x: 10,
        y: 700 - (ROW_MARGIN * rowIndex),
        text: row.label,
        size_enum: 6,
        **colorForText(args, rowIndex)
      }

      if row.value
        displayValue = row.value
        if row.leftright
          displayValue = "< #{row.value} >"
        end
        args.outputs.labels << {
          x: 150,
          y: 700 - (ROW_MARGIN * rowIndex),
          text: displayValue,
          size_enum: 6,
          **colorForText(args, rowIndex)
        }
      end

    end

    # if we have a new message, read it out!
    if args.state.readout != args.state.lastReadout
      # clear any wait between announcements
      args.outputs.a11y_clear_pending_notifications!

      # announce any new readout
      # args.outputs.a11y[:readout] = {
      #   a11y_text: args.state.readout,
      #   a11y_trait: :notification
      # }
      FFI::Eclair.speak(args.state.readout)

      args.state.lastReadout = args.state.readout
    end

  end
end
