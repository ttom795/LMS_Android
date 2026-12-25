/* iOS app-container paths.
 *
 * SDL_GetPrefPath points at Application Support, which the Files app cannot
 * show, and the game folder has to be reachable so the user can copy their
 * install in: use Documents (UIFileSharingEnabled and
 * LSSupportsOpeningDocumentsInPlace are set in ios/Info.plist.in). */
#import <Foundation/Foundation.h>
#include <stdio.h>

int rt_ios_paths(char *game, size_t game_sz, char *save, size_t save_sz, char *log, size_t log_sz) {
    @autoreleasepool {
        NSArray<NSString *> *docs = NSSearchPathForDirectoriesInDomains(
            NSDocumentDirectory, NSUserDomainMask, YES);
        if (docs.count == 0)
            return 0;

        NSString *base = docs[0];
        NSString *gameDir = [base stringByAppendingPathComponent:@"game"];
        NSString *saveDir = [base stringByAppendingPathComponent:@"save"];
        NSFileManager *fm = [NSFileManager defaultManager];
        [fm createDirectoryAtPath:gameDir withIntermediateDirectories:YES attributes:nil error:nil];
        [fm createDirectoryAtPath:saveDir withIntermediateDirectories:YES attributes:nil error:nil];

        snprintf(game, game_sz, "%s", gameDir.fileSystemRepresentation);
        snprintf(save, save_sz, "%s", saveDir.fileSystemRepresentation);
        snprintf(log, log_sz, "%s/log.txt", base.fileSystemRepresentation);
        return 1;
    }
}
