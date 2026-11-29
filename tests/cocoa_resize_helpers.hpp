#pragma once
#import <Cocoa/Cocoa.h>
// Real Cocoa events in window coordinates; resizing can move the window, so
// convert the original screen anchor again for each event.
inline void dragResizeGrip(NSView* view, NSWindow* window, double dx, double dy) {
    NSPoint local = [view convertPoint:NSMakePoint(1270, 850) toView:nil];
    NSPoint start = [window convertPointToScreen:local];
    auto event = [&](NSEventType type, NSPoint screen) {
        return [NSEvent mouseEventWithType:type location:[window convertPointFromScreen:screen]
            modifierFlags:0 timestamp:0 windowNumber:window.windowNumber context:nil
            eventNumber:0 clickCount:1 pressure:1];
    };
    [view mouseDown:event(NSEventTypeLeftMouseDown, start)];
    NSPoint end = NSMakePoint(start.x + dx, start.y - dy);
    [view mouseDragged:event(NSEventTypeLeftMouseDragged, end)];
    [view mouseUp:event(NSEventTypeLeftMouseUp, end)];
}
