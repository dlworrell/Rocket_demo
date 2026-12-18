// SPDX-FileCopyrightText: 2026 Donovan Worrell
// SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

import SwiftUI

struct ContentView: View {
    @State private var height: Double = 5

    private var rocketText: String {
        RocketBridge.render(height: Int(height))
    }

    var body: some View {
        NavigationStack {
            VStack(alignment: .leading, spacing: 16) {
                Text("ASCII Rocket Demo")
                    .font(.title.bold())

                HStack {
                    Text("Height: \(Int(height))")
                    Slider(value: $height, in: 1...20, step: 1)
                }

                ScrollView([.vertical, .horizontal]) {
                    Text(rocketText)
                        .font(.system(.body, design: .monospaced))
                        .textSelection(.enabled)
                        .frame(maxWidth: .infinity, alignment: .leading)
                        .padding()
                        .background(.thinMaterial)
                        .clipShape(RoundedRectangle(cornerRadius: 12))
                }

                Spacer()
            }
            .padding()
            .navigationTitle("Rocket")
        }
    }
}

#Preview {
    ContentView()
}
