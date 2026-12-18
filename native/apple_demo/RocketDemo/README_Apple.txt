Apple setup notes:

1. Create a new Xcode app project named RocketDemo using SwiftUI.
2. Add these files to the project:
   - ContentView.swift
   - RocketDemoApp.swift
   - RocketBridge.swift
   - RocketBridge.h
   - ../../c_core/rocket.c
   - ../../c_core/rocket.h
   - ../../c_core/rocket_buffer.c
   - ../../c_core/rocket_buffer.h
3. Create a bridging header if Xcode asks, or set the Objective-C Bridging Header build setting
   to point at RocketDemo/RocketBridge.h
4. Build for iPhone simulator, iPhone device, or macOS.

The Swift bridge calls the C core and displays the rocket in a monospaced text view.
