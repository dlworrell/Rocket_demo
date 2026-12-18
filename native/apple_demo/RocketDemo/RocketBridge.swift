// SPDX-FileCopyrightText: 2026 Donovan Worrell
// SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

import Foundation

enum RocketBridge {
    static func render(height: Int) -> String {
        let capacity = 8192
        let buffer = UnsafeMutablePointer<CChar>.allocate(capacity: capacity)
        defer { buffer.deallocate() }

        _ = rocket_render_to_buffer(Int32(height), buffer, capacity)
        return String(cString: buffer)
    }
}
