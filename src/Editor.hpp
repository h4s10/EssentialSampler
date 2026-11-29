#pragma once
#include "Engine.hpp"
#include <functional>
namespace hasio { inline constexpr int editorWidth = 1280, editorHeight = 860;
inline constexpr int editorMinWidth = 768, editorMinHeight = 516, editorMaxWidth = 2560, editorMaxHeight = 1720; }
#ifdef __OBJC__
#import <Cocoa/Cocoa.h>
@interface HLView : NSView
- (instancetype)initWithModel:(std::shared_ptr<hasio::Model>)model;
- (void)setBeginEdit:(std::function<void(uint32_t)>)begin
              change:(std::function<void(uint32_t, double)>)change
                 end:(std::function<void(uint32_t)>)end
               dirty:(std::function<void()>)dirty;
- (void)setResizeRequest:(std::function<void(NSSize)>)request;
- (void)setHosted:(BOOL)hosted;
- (void)detach;
- (void)loadPath:(NSString*)path;
- (void)stopNotes;
@end
#endif
