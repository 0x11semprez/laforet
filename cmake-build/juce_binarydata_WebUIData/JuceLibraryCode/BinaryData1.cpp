/* ==================================== JUCER_BINARY_RESOURCE ====================================

   This is an auto-generated file: Any edits you make may be overwritten!

*/

#include <cstring>

namespace WebUIData
{

//================== index.css ==================
static const unsigned char temp_binary_data_0[] =
".plugin-container{display:flex;flex-direction:column;align-items:center;gap:24px;padding:32px}.plugin-title{font-size:20px;font-weight:600;letter-spacing:2px;text-transform:uppercase;color:#333}.gain-control{display:flex;flex-direction:column;align-i"
"tems:center;gap:12px}.gain-label{font-size:12px;font-weight:500;text-transform:uppercase;letter-spacing:1px;color:#666}.gain-slider{writing-mode:vertical-lr;direction:rtl;-webkit-appearance:slider-vertical;-moz-appearance:slider-vertical;appearance:s"
"lider-vertical;width:32px;height:180px;accent-color:#4a9e4a;cursor:pointer}.gain-value{font-size:13px;font-variant-numeric:tabular-nums;color:#444}*,*:before,*:after{box-sizing:border-box;margin:0;padding:0}body{font-family:-apple-system,BlinkMacSyst"
"emFont,Segoe UI,Roboto,sans-serif;background:#e9ffcc;color:#1a1a1a;overflow:hidden;user-select:none;-webkit-user-select:none}#root{width:100vw;height:100vh;display:flex;align-items:center;justify-content:center}\n";

const char* index_css = (const char*) temp_binary_data_0;

}

#include "WebUIData.h"

namespace WebUIData
{

const char* getNamedResource (const char* resourceNameUTF8, int& numBytes);
const char* getNamedResource (const char* resourceNameUTF8, int& numBytes)
{
    unsigned int hash = 0;

    if (resourceNameUTF8 != nullptr)
        while (*resourceNameUTF8 != 0)
            hash = 31 * hash + (unsigned int) *resourceNameUTF8++;

    switch (hash)
    {
        case 0xcfe32116:  numBytes = 962; return index_css;
        case 0x06b4bfd6:  numBytes = 235309; return index_js;
        case 0x2c834af8:  numBytes = 376; return index_html;
        default: break;
    }

    numBytes = 0;
    return nullptr;
}

const char* namedResourceList[] =
{
    "index_css",
    "index_js",
    "index_html"
};

const char* originalFilenames[] =
{
    "index.css",
    "index.js",
    "index.html"
};

const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8);
const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8)
{
    for (unsigned int i = 0; i < (sizeof (namedResourceList) / sizeof (namedResourceList[0])); ++i)
        if (strcmp (namedResourceList[i], resourceNameUTF8) == 0)
            return originalFilenames[i];

    return nullptr;
}

}
