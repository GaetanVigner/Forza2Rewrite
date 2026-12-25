// Forza Motorsport 2's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside the ones
// the build's binders find on their own (CMakeLists.txt: any360_bind_xdk_crt, any360_bind_xapi_fibers,
// any360_bind_d3d_textures). Each binding keeps the function's own code as its fallback; --any360_xdk_natives=false
// runs the functions' own code alone. Each address is the function Any360's tools/native_recognise.py pairs, same
// instructions, with the one another title binds to the same handler (db/xdk.json).
// The D3D state setters read the device's fields through this runtime's layout (d3d_layout.h, made by the build:
// CMakeLists.txt, any360_d3d_layout, from Any360's titles/forza2/d3d_layout.json).
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

extern "C" void sub_8236E780(PPCContext& __restrict ctx, uint8_t* base);

// The D3D device layout of this title's runtime, set before the title's first D3D call.
[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(forza2_d3d::kLayout), true);
// The runtime's window scissor packets (sub_8236E780) that the scissor and viewport setters call.
[[maybe_unused]] static const bool kScissorPacketsSet =
    (::any360::host::rexglue::xdk::d3d_state::g_scissor_packets = &sub_8236E780, true);

// XAudio (tools/xaudio_bindings.py forza2): the mix with lock 0x829F102C, XMemSet sub_8240BDF0 stepping by the global
// 0x82997D54, vmaddfp fused; its ramp, form A; the I3DL2 reverb, build B.
ANY360_XDK_BIND_XAUDIO_MIX(823F29A8, 0x829F102C, 0x82997D54, kFused)
ANY360_XDK_BIND_XAUDIO_MIX_RAMP(823F2880, kA, kFused)
ANY360_XDK_BIND_XAUDIO_I3DL2(823EFE68, kB, kFused)

// XAudio's fills of a block (the build's float count)
ANY360_XDK_BIND_WITH(823F3CD0, XAudioFill, 512)  // XAudio fill 512
ANY360_XDK_BIND_WITH(823F3DA0, XAudioFill, 2048)  // XAudio fill 2048
ANY360_XDK_BIND_WITH(823F3E08, XAudioFill, 256)  // XAudio fill 256
ANY360_XDK_BIND_WITH(823F3E70, XAudioFill, 1024)  // XAudio fill 1024
ANY360_XDK_BIND_WITH(823F3ED8, XAudioFill, 4096)  // XAudio fill 4096

// C runtime functions tools/xdk_crt.py does not find by signature
ANY360_XDK_BIND(82415C58, CrtStrncpy)  // strncpy
ANY360_XDK_BIND(82416948, CrtWcslen)  // wcslen
ANY360_XDK_BIND(82416970, CrtStrrchr)  // strrchr
ANY360_XDK_BIND(82417180, CrtStrchr)  // strchr
ANY360_XDK_BIND(824171C0, CrtWcscmp)  // wcscmp
ANY360_XDK_BIND(8241CFB8, CrtSetExp)  // _set_exp
ANY360_XDK_BIND(8241CFE0, CrtGetExp)  // _get_exp
ANY360_XDK_BIND(8241D030, CrtSptype)  // _sptype
ANY360_XDK_BIND(8241DE18, CrtTolower)  // tolower
ANY360_XDK_BIND(82757FC0, CrtToupper)  // toupper
ANY360_XDK_BIND(82758708, CrtStrncat)  // strncat
ANY360_XDK_BIND(82803CE8, CrtWcsncpy)  // wcsncpy
ANY360_XDK_BIND(82414530, CrtMemset)  // memset
ANY360_XDK_BIND(824145D0, CrtStricmp)  // _stricmp
// sin and cos with this build's tables (CrtTrigBuild: its globals, constants and table)
static constexpr ::any360::xdk::CrtTrigBuild kTrig{0x82997E88, 0x82001BA8, 0x82998278};
ANY360_XDK_BIND_WITH(82413ED8, CrtSin, kTrig)  // sin
ANY360_XDK_BIND_WITH(82413FA8, CrtCos, kTrig)  // cos
// asin and atan2 with this build's coefficient tables
static constexpr ::any360::xdk::CrtAsinBuild kAsin{0x82997F80};
static constexpr ::any360::xdk::CrtAtan2Build kAtan2{0x82997DD0};
ANY360_XDK_BIND_WITH(82417300, CrtAsin, kAsin)  // asin
ANY360_XDK_BIND_WITH(82413D68, CrtAtan2, kAtan2)  // atan2
ANY360_XDK_BIND(82413E98, CrtCeilNative)  // ceil
ANY360_XDK_BIND(82414080, CrtFloorNative)  // floor

// XAPI
ANY360_XDK_BIND(824117D0, XapiSetLastError)  // SetLastError
ANY360_XDK_BIND(82411820, XapiGetLastError)  // GetLastError
ANY360_XDK_BIND_WITH(8240BDF0, XMemSet, 0x82997D54)  // XMemSet
ANY360_XDK_BIND_WITH(8240BAA8, XMemCpy, 0x82997D50)  // XMemCpy

// libpng
ANY360_XDK_BIND(823B1050, PngReadFilterRow)  // png_read_filter_row

// zlib
ANY360_XDK_BIND(823C58B8, ZlibInflateFast)  // zlib inflate_fast

// D3D (the fields they read: d3d_layout.h)
ANY360_XDK_BIND(823697D8, D3dState<::any360::host::rexglue::xdk::d3d_state::ResourceType>)  // D3DResource_GetType
ANY360_XDK_BIND(82369FF0, D3dState<::any360::host::rexglue::xdk::d3d_state::VertexBufferUnlock>)  // D3DVertexBuffer_Unlock
ANY360_XDK_BIND(8236A1F8, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureDimensions>)  // D3D_TextureDimensions
ANY360_XDK_BIND(8236A340, D3dState<::any360::host::rexglue::xdk::d3d_state::FormatBlock>)  // D3D_GpuFormatBlock
ANY360_XDK_BIND(8236A460, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureLevelBytes>)  // D3D_TextureLevelBytes
ANY360_XDK_BIND(8236C208, D3dState<::any360::host::rexglue::xdk::d3d_state::SetTexture>)  // D3DDevice_SetTexture
ANY360_XDK_BIND(8236D958, D3dSetShaderConstants)  // D3D set shader constants
ANY360_XDK_BIND(8236DA60, D3dState<::any360::host::rexglue::xdk::d3d_state::PixelConstants>)  // D3DDevice_SetPixelShaderConstantF
ANY360_XDK_BIND(8236DB68, D3dState<::any360::host::rexglue::xdk::d3d_state::BoolConstants<false>>)  // D3DDevice_SetVertexShaderConstantB
ANY360_XDK_BIND(8236DBC8, D3dState<::any360::host::rexglue::xdk::d3d_state::BoolConstants<true>>)  // D3DDevice_SetPixelShaderConstantB
ANY360_XDK_BIND(8236DC28, D3dState<::any360::host::rexglue::xdk::d3d_state::IntConstants<false>>)  // D3DDevice_SetVertexShaderConstantI
ANY360_XDK_BIND(8236DC80, D3dState<::any360::host::rexglue::xdk::d3d_state::IntConstants<true>>)  // D3DDevice_SetPixelShaderConstantI
ANY360_XDK_BIND(8236DD10, D3dState<::any360::host::rexglue::xdk::d3d_state::SetShader<false>>)  // D3DDevice_SetPixelShader
ANY360_XDK_BIND(8236E010, D3dState<::any360::host::rexglue::xdk::d3d_state::SetShader<true>>)  // D3DDevice_SetVertexShader
ANY360_XDK_BIND(8236E228, D3dState<::any360::host::rexglue::xdk::d3d_state::SetIndices>)  // D3DDevice_SetIndices
ANY360_XDK_BIND(8236EA60, D3dState<::any360::host::rexglue::xdk::d3d_state::CullMode>)  // D3DDevice_SetRenderState_CullMode
ANY360_XDK_BIND(8236EA80, D3dState<::any360::host::rexglue::xdk::d3d_state::GetRenderState<::any360::xdk::D3dRenderStateRead::kCullMode>>)  // D3DDevice_GetRenderState_CullMode
ANY360_XDK_BIND(8236EA90, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kFillMode>>)  // D3DDevice_SetRenderState_FillMode
ANY360_XDK_BIND(8236EAB0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetFillMode>>)  // D3DDevice_GetRenderState_FillMode
ANY360_XDK_BIND(8236EAC0, D3dState<::any360::host::rexglue::xdk::d3d_state::AlphaTestEnable>)  // D3DDevice_SetRenderState_AlphaTestEnable
ANY360_XDK_BIND(8236EAE8, D3dState<::any360::host::rexglue::xdk::d3d_state::GetRenderState<::any360::xdk::D3dRenderStateRead::kAlphaTestEnable>>)  // D3DDevice_GetRenderState_AlphaTestEnable
ANY360_XDK_BIND(8236EAF8, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendEnable>)  // D3DDevice_SetRenderState_AlphaBlendEnable
ANY360_XDK_BIND(8236EB78, D3dState<::any360::host::rexglue::xdk::d3d_state::GetRenderState<::any360::xdk::D3dRenderStateRead::kBlendEnable>>)  // D3DDevice_GetRenderState_AlphaBlendEnable
ANY360_XDK_BIND(8236EB88, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorOperation>>)  // D3DDevice_SetRenderState_BlendOp
ANY360_XDK_BIND(8236EC08, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetBlendOp>>)  // D3DDevice_GetRenderState_BlendOp
ANY360_XDK_BIND(8236EC18, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorSource>>)  // D3DDevice_SetRenderState_SrcBlend
ANY360_XDK_BIND(8236EC98, D3dState<::any360::host::rexglue::xdk::d3d_state::GetRenderState<::any360::xdk::D3dRenderStateRead::kSrcBlend>>)  // D3DDevice_GetRenderState_SrcBlend
ANY360_XDK_BIND(8236ECA8, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorDestination>>)  // D3DDevice_SetRenderState_DestBlend
ANY360_XDK_BIND(8236ED28, D3dState<::any360::host::rexglue::xdk::d3d_state::GetRenderState<::any360::xdk::D3dRenderStateRead::kDestBlend>>)  // D3DDevice_GetRenderState_DestBlend
ANY360_XDK_BIND(8236ED38, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaOperation>>)  // D3DDevice_SetRenderState_BlendOpAlpha
ANY360_XDK_BIND(8236ED98, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetBlendOpAlpha>>)  // D3DDevice_GetRenderState_BlendOpAlpha
ANY360_XDK_BIND(8236EDA8, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaSource>>)  // D3DDevice_SetRenderState_SrcBlendAlpha
ANY360_XDK_BIND(8236EE18, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaDestination>>)  // D3DDevice_SetRenderState_DestBlendAlpha
ANY360_XDK_BIND(8236EE88, D3dState<::any360::host::rexglue::xdk::d3d_state::SeparateAlphaBlend>)  // D3DDevice_SetRenderState_SeparateAlphaBlendEnable
ANY360_XDK_BIND(8236EF88, D3dState<::any360::host::rexglue::xdk::d3d_state::AlphaFunc>)  // D3DDevice_SetRenderState_AlphaFunc
ANY360_XDK_BIND(8236EFA8, D3dState<::any360::host::rexglue::xdk::d3d_state::GetRenderState<::any360::xdk::D3dRenderStateRead::kAlphaFunc>>)  // D3DDevice_GetRenderState_AlphaFunc
ANY360_XDK_BIND(8236EFB8, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendFactor>)  // D3DDevice_SetRenderState_BlendFactor
ANY360_XDK_BIND(8236F058, D3dState<::any360::host::rexglue::xdk::d3d_state::GetBlendFactor>)  // D3DDevice_GetRenderState_BlendFactor
ANY360_XDK_BIND(8236F180, D3dState<::any360::host::rexglue::xdk::d3d_state::ZEnable>)  // D3DDevice_SetRenderState_ZEnable
ANY360_XDK_BIND(8236F1C0, D3dState<::any360::host::rexglue::xdk::d3d_state::ZWriteEnable>)  // D3DDevice_SetRenderState_ZWriteEnable
ANY360_XDK_BIND(8236F1E0, D3dState<::any360::host::rexglue::xdk::d3d_state::GetRenderState<::any360::xdk::D3dRenderStateRead::kZWriteEnable>>)  // D3DDevice_GetRenderState_ZWriteEnable
ANY360_XDK_BIND(8236F1F0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kZFunc>>)  // D3DDevice_SetRenderState_ZFunc
ANY360_XDK_BIND(8236F218, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetZFunc>>)  // D3DDevice_GetRenderState_ZFunc
ANY360_XDK_BIND(8236F268, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kTwoSidedStencilMode>>)  // D3DDevice_SetRenderState_TwoSidedStencilMode
ANY360_XDK_BIND(8236F290, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetTwoSidedStencilMode>>)  // D3DDevice_GetRenderState_TwoSidedStencilMode
ANY360_XDK_BIND(8236F2A0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilFunc>>)  // D3DDevice_SetRenderState_StencilFunc
ANY360_XDK_BIND(8236F2C0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetStencilFunc>>)  // D3DDevice_GetRenderState_StencilFunc
ANY360_XDK_BIND(8236F2D0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilFail>>)  // D3DDevice_SetRenderState_StencilFail
ANY360_XDK_BIND(8236F2F8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetStencilFail>>)  // D3DDevice_GetRenderState_StencilFail
ANY360_XDK_BIND(8236F308, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilZFail>>)  // D3DDevice_SetRenderState_StencilZFail
ANY360_XDK_BIND(8236F330, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetStencilZFail>>)  // D3DDevice_GetRenderState_StencilZFail
ANY360_XDK_BIND(8236F340, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilPass>>)  // D3DDevice_SetRenderState_StencilPass
ANY360_XDK_BIND(8236F360, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetStencilPass>>)  // D3DDevice_GetRenderState_StencilPass
ANY360_XDK_BIND(8236F370, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilFunc>>)  // D3DDevice_SetRenderState_CCW_StencilFunc
ANY360_XDK_BIND(8236F390, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetCcwStencilFunc>>)  // D3DDevice_GetRenderState_CCW_StencilFunc
ANY360_XDK_BIND(8236F3A0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilFail>>)  // D3DDevice_SetRenderState_CCW_StencilFail
ANY360_XDK_BIND(8236F3C8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetCcwStencilFail>>)  // D3DDevice_GetRenderState_CCW_StencilFail
ANY360_XDK_BIND(8236F3D8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilZFail>>)  // D3DDevice_SetRenderState_CCW_StencilZFail
ANY360_XDK_BIND(8236F400, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetCcwStencilZFail>>)  // D3DDevice_GetRenderState_CCW_StencilZFail
ANY360_XDK_BIND(8236F410, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilPass>>)  // D3DDevice_SetRenderState_CCW_StencilPass
ANY360_XDK_BIND(8236F430, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetCcwStencilPass>>)  // D3DDevice_GetRenderState_CCW_StencilPass
ANY360_XDK_BIND(8236F440, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilRef>>)  // D3DDevice_SetRenderState_StencilRef
ANY360_XDK_BIND(8236F460, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilMask>>)  // D3DDevice_SetRenderState_StencilMask
ANY360_XDK_BIND(8236F480, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilWriteMask>>)  // D3DDevice_SetRenderState_StencilWriteMask
ANY360_XDK_BIND(8236F4A0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilRef>>)  // D3DDevice_SetRenderState_CCW_StencilRef
ANY360_XDK_BIND(8236F4C0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilMask>>)  // D3DDevice_SetRenderState_CCW_StencilMask
ANY360_XDK_BIND(8236F4E0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilWriteMask>>)  // D3DDevice_SetRenderState_CCW_StencilWriteMask
ANY360_XDK_BIND(8236F500, D3dState<::any360::host::rexglue::xdk::d3d_state::ClipPlaneEnable>)  // D3DDevice_SetRenderState_ClipPlaneEnable
ANY360_XDK_BIND(8236F558, D3dState<::any360::host::rexglue::xdk::d3d_state::SlopeScaleDepthBias>)  // D3DDevice_SetRenderState_SlopeScaleDepthBias
ANY360_XDK_BIND(8236F620, D3dState<::any360::host::rexglue::xdk::d3d_state::DepthBias>)  // D3DDevice_SetRenderState_DepthBias
ANY360_XDK_BIND(8236F6C8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kMultiSampleAntiAlias>>)  // D3DDevice_SetRenderState_MultiSampleAntiAlias
ANY360_XDK_BIND(8236F6E8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetMultiSampleAntiAlias>>)  // D3DDevice_GetRenderState_MultiSampleAntiAlias
ANY360_XDK_BIND(8236F938, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap0>>)  // D3DDevice_SetRenderState_Wrap0
ANY360_XDK_BIND(8236F958, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap1>>)  // D3DDevice_SetRenderState_Wrap1
ANY360_XDK_BIND(8236F980, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap2>>)  // D3DDevice_SetRenderState_Wrap2
ANY360_XDK_BIND(8236F9A8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap3>>)  // D3DDevice_SetRenderState_Wrap3
ANY360_XDK_BIND(8236F9D0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap4>>)  // D3DDevice_SetRenderState_Wrap4
ANY360_XDK_BIND(8236F9F8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap5>>)  // D3DDevice_SetRenderState_Wrap5
ANY360_XDK_BIND(8236FA20, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap6>>)  // D3DDevice_SetRenderState_Wrap6
ANY360_XDK_BIND(8236FA48, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap7>>)  // D3DDevice_SetRenderState_Wrap7
ANY360_XDK_BIND(8236FA68, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap8>>)  // D3DDevice_SetRenderState_Wrap8
ANY360_XDK_BIND(8236FA88, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap9>>)  // D3DDevice_SetRenderState_Wrap9
ANY360_XDK_BIND(8236FAB0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap10>>)  // D3DDevice_SetRenderState_Wrap10
ANY360_XDK_BIND(8236FAD8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap11>>)  // D3DDevice_SetRenderState_Wrap11
ANY360_XDK_BIND(8236FB00, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap12>>)  // D3DDevice_SetRenderState_Wrap12
ANY360_XDK_BIND(8236FB28, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap13>>)  // D3DDevice_SetRenderState_Wrap13
ANY360_XDK_BIND(8236FB50, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap14>>)  // D3DDevice_SetRenderState_Wrap14
ANY360_XDK_BIND(8236FB78, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap15>>)  // D3DDevice_SetRenderState_Wrap15
ANY360_XDK_BIND(8236FBA8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetWrap1>>)  // D3DDevice_GetRenderState_Wrap1
ANY360_XDK_BIND(8236FBB8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetWrap2>>)  // D3DDevice_GetRenderState_Wrap2
ANY360_XDK_BIND(8236FBC8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetWrap3>>)  // D3DDevice_GetRenderState_Wrap3
ANY360_XDK_BIND(8236FBE8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetWrap5>>)  // D3DDevice_GetRenderState_Wrap5
ANY360_XDK_BIND(8236FC08, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetWrap7>>)  // D3DDevice_GetRenderState_Wrap7
ANY360_XDK_BIND(8236FC38, D3dState<::any360::host::rexglue::xdk::d3d_state::ViewportEnable>)  // D3DDevice_SetRenderState_ViewportEnable
ANY360_XDK_BIND(82370028, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kPrimitiveResetEnable>>)  // D3DDevice_SetRenderState_PrimitiveResetEnable
ANY360_XDK_BIND(82370048, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetPrimitiveResetEnable>>)  // D3DDevice_GetRenderState_PrimitiveResetEnable
ANY360_XDK_BIND(82370058, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kPrimitiveResetIndex>>)  // D3DDevice_SetRenderState_PrimitiveResetIndex
ANY360_XDK_BIND(82370080, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAlphaToMaskEnable>>)  // D3DDevice_SetRenderState_AlphaToMaskEnable
ANY360_XDK_BIND(823700A0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetAlphaToMaskEnable>>)  // D3DDevice_GetRenderState_AlphaToMaskEnable
ANY360_XDK_BIND(823700B0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAlphaToMaskOffsets>>)  // D3DDevice_SetRenderState_AlphaToMaskOffsets
ANY360_XDK_BIND(82370238, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlBit3>>)  // D3D_SetHiZControlBit3
ANY360_XDK_BIND(82370258, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetHiZControlBit3>>)  // D3D_GetHiZControlBit3
ANY360_XDK_BIND(82370268, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlBit2>>)  // D3D_SetHiZControlBit2
ANY360_XDK_BIND(82370288, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetHiZControlBit2>>)  // D3D_GetHiZControlBit2
ANY360_XDK_BIND(82370298, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlBit5>>)  // D3D_SetHiZControlBit5
ANY360_XDK_BIND(823702B8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetHiZControlBit5>>)  // D3D_GetHiZControlBit5
ANY360_XDK_BIND(823702C8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlByte1>>)  // D3D_SetHiZControlByte1
ANY360_XDK_BIND(82370318, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerFilter<false>>)  // D3DDevice_SetSamplerState_MinFilter
ANY360_XDK_BIND(82370408, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerLodFlag<1>>)  // D3DDevice_SetSamplerState_LodByteBit1
ANY360_XDK_BIND(823704A0, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerFilter<true>>)  // D3DDevice_SetSamplerState_MagFilter
ANY360_XDK_BIND(82370590, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerLodFlag<0>>)  // D3DDevice_SetSamplerState_LodByteBit0
ANY360_XDK_BIND(82370628, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kMipFilter>>)  // D3DDevice_SetSamplerState_MipFilter
ANY360_XDK_BIND(82370668, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetMipFilter>>)  // D3DDevice_GetSamplerState_MipFilter
ANY360_XDK_BIND(82370718, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerAnisotropy>)  // D3DDevice_SetSamplerState_MaxAnisotropy
ANY360_XDK_BIND(82370780, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetMaxAnisotropy>>)  // D3DDevice_GetSamplerState_MaxAnisotropy
ANY360_XDK_BIND(82370948, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetMaxMipLevel>>)  // D3DDevice_GetSamplerState_MaxMipLevel
ANY360_XDK_BIND(823709D8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kBorderColor>>)  // D3DDevice_SetSamplerState_BorderColor
ANY360_XDK_BIND(82370A28, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetBorderColor>>)  // D3DDevice_GetSamplerState_BorderColor
ANY360_XDK_BIND(82370A48, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAddressU>>)  // D3DDevice_SetSamplerState_AddressU
ANY360_XDK_BIND(82370A80, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetAddressU>>)  // D3DDevice_GetSamplerState_AddressU
ANY360_XDK_BIND(82370A98, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAddressV>>)  // D3DDevice_SetSamplerState_AddressV
ANY360_XDK_BIND(82370AD0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetAddressV>>)  // D3DDevice_GetSamplerState_AddressV
ANY360_XDK_BIND(82370AE8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAddressW>>)  // D3DDevice_SetSamplerState_AddressW
ANY360_XDK_BIND(82370B20, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kGetAddressW>>)  // D3DDevice_GetSamplerState_AddressW
ANY360_XDK_BIND(82370B38, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kTrilinearThreshold>>)  // D3DDevice_SetSamplerState_TrilinearThreshold
ANY360_XDK_BIND(82370B90, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHGradientExpAdjust>>)  // D3DDevice_SetSamplerState_HGradientExpAdjust
ANY360_XDK_BIND(82370BE8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kVGradientExpAdjust>>)  // D3DDevice_SetSamplerState_VGradientExpAdjust
ANY360_XDK_BIND(82370C40, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kForceBorderWToMax>>)  // D3D_SetSamplerForceBorderWToMax
ANY360_XDK_BIND(82370CF8, D3dState<::any360::host::rexglue::xdk::d3d_state::ApplyScissor>)  // D3D_ApplyScissor
ANY360_XDK_BIND(82370E48, D3dState<::any360::host::rexglue::xdk::d3d_state::SetStreamSource>)  // D3DDevice_SetStreamSource
ANY360_XDK_BIND(82370F68, D3dState<::any360::host::rexglue::xdk::d3d_state::SetVertexDeclaration>)  // D3DDevice_SetVertexDeclaration
ANY360_XDK_BIND(82371348, D3dState<::any360::host::rexglue::xdk::d3d_state::ViewportFloats>)  // D3D_SetViewportFloats
ANY360_XDK_BIND(823715C0, D3dState<::any360::host::rexglue::xdk::d3d_state::Viewport>)  // D3DDevice_SetViewport
ANY360_XDK_BIND(82376FE8, D3dState<::any360::host::rexglue::xdk::d3d_state::FlushCpuRange>)  // D3D_FlushCpuCacheRange
ANY360_XDK_BIND_WITH(82382928, D3dDirtyWords, forza2_d3d::kLayout.command_cursor)  // D3D dirty words
ANY360_XDK_BIND_WITH(82382CC8, D3dDirtyConstants, forza2_d3d::kLayout.command_cursor)  // D3D dirty constants

// The self-test's cases of the D3D, C runtime and XAudio replacements above (any360_d3d_selftest): the title's own code and the
// replacement on generated inputs, on a copy of the device.
#include "any360/host/d3d_cases.h"
#include "any360/host/xdk_cases.h"
// wcschr is bound by the build (out/build/forza2_xdk_crt.cpp); its case below names the title's function
extern "C" void __imp__sub_82803C98(PPCContext& __restrict ctx, uint8_t* base);

namespace {
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace cs = ::any360::host::rexglue::d3d::state;
using namespace ::any360::host::rexglue::d3d;
ANY360_D3D_CASE(f823697d8, "D3DResource_GetType", __imp__sub_823697D8, State<xs::ResourceType, cs::ResourceTypes>);
ANY360_D3D_CASE(f82369ff0, "D3DVertexBuffer_Unlock", __imp__sub_82369FF0, State<xs::VertexBufferUnlock, cs::VertexBufferUnlocks>);
ANY360_D3D_CASE(f8236a1f8, "D3D_TextureDimensions", __imp__sub_8236A1F8, State<xs::TextureDimensions, cs::TextureDimensionInputs>);
ANY360_D3D_CASE(f8236a340, "D3D_GpuFormatBlock", __imp__sub_8236A340, State<xs::FormatBlock, cs::FormatBlocks>);
ANY360_D3D_CASE(f8236a460, "D3D_TextureLevelBytes", __imp__sub_8236A460, State<xs::TextureLevelBytes, cs::TextureLevelInputs>);
ANY360_D3D_CASE(f8236c208, "D3DDevice_SetTexture", __imp__sub_8236C208, State<xs::SetTexture, cs::Texture>);
ANY360_D3D_CASE(f8236d958, "D3D set shader constants", __imp__sub_8236D958, SetShaderConstants);
ANY360_D3D_CASE(f8236da60, "D3DDevice_SetPixelShaderConstantF", __imp__sub_8236DA60, State<xs::PixelConstants, cs::PixelFloats>);
ANY360_D3D_CASE(f8236db68, "D3DDevice_SetVertexShaderConstantB", __imp__sub_8236DB68, State<xs::BoolConstants<false>, cs::Constants<128, 4>>);
ANY360_D3D_CASE(f8236dbc8, "D3DDevice_SetPixelShaderConstantB", __imp__sub_8236DBC8, State<xs::BoolConstants<true>, cs::Constants<128, 4>>);
ANY360_D3D_CASE(f8236dc28, "D3DDevice_SetVertexShaderConstantI", __imp__sub_8236DC28, State<xs::IntConstants<false>, cs::Constants<16, 16>>);
ANY360_D3D_CASE(f8236dc80, "D3DDevice_SetPixelShaderConstantI", __imp__sub_8236DC80, State<xs::IntConstants<true>, cs::Constants<16, 16>>);
ANY360_D3D_CASE(f8236dd10, "D3DDevice_SetPixelShader", __imp__sub_8236DD10, State<xs::SetShader<false>, cs::Shader<false>>);
ANY360_D3D_CASE(f8236e010, "D3DDevice_SetVertexShader", __imp__sub_8236E010, State<xs::SetShader<true>, cs::Shader<true>>);
ANY360_D3D_CASE(f8236e228, "D3DDevice_SetIndices", __imp__sub_8236E228, State<xs::SetIndices, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236ea60, "D3DDevice_SetRenderState_CullMode", __imp__sub_8236EA60, State<xs::CullMode, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236ea80, "D3DDevice_GetRenderState_CullMode", __imp__sub_8236EA80, State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kCullMode>, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236ea90, "D3DDevice_SetRenderState_FillMode", __imp__sub_8236EA90, State<xs::Field<::any360::xdk::d3d_fields::kFillMode>, cs::FieldInputs<::any360::xdk::d3d_fields::kFillMode>>);
ANY360_D3D_CASE(f8236eab0, "D3DDevice_GetRenderState_FillMode", __imp__sub_8236EAB0, State<xs::Field<::any360::xdk::d3d_fields::kGetFillMode>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetFillMode>>);
ANY360_D3D_CASE(f8236eac0, "D3DDevice_SetRenderState_AlphaTestEnable", __imp__sub_8236EAC0, State<xs::AlphaTestEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236eae8, "D3DDevice_GetRenderState_AlphaTestEnable", __imp__sub_8236EAE8, State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kAlphaTestEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236eaf8, "D3DDevice_SetRenderState_AlphaBlendEnable", __imp__sub_8236EAF8, State<xs::BlendEnable, cs::Blend>);
ANY360_D3D_CASE(f8236eb78, "D3DDevice_GetRenderState_AlphaBlendEnable", __imp__sub_8236EB78, State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kBlendEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236eb88, "D3DDevice_SetRenderState_BlendOp", __imp__sub_8236EB88, State<xs::BlendField<::any360::xdk::D3dBlendField::kColorOperation>, cs::Blend>);
ANY360_D3D_CASE(f8236ec08, "D3DDevice_GetRenderState_BlendOp", __imp__sub_8236EC08, State<xs::Field<::any360::xdk::d3d_fields::kGetBlendOp>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetBlendOp>>);
ANY360_D3D_CASE(f8236ec18, "D3DDevice_SetRenderState_SrcBlend", __imp__sub_8236EC18, State<xs::BlendField<::any360::xdk::D3dBlendField::kColorSource>, cs::Blend>);
ANY360_D3D_CASE(f8236ec98, "D3DDevice_GetRenderState_SrcBlend", __imp__sub_8236EC98, State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kSrcBlend>, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236eca8, "D3DDevice_SetRenderState_DestBlend", __imp__sub_8236ECA8, State<xs::BlendField<::any360::xdk::D3dBlendField::kColorDestination>, cs::Blend>);
ANY360_D3D_CASE(f8236ed28, "D3DDevice_GetRenderState_DestBlend", __imp__sub_8236ED28, State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kDestBlend>, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236ed38, "D3DDevice_SetRenderState_BlendOpAlpha", __imp__sub_8236ED38, State<xs::BlendField<::any360::xdk::D3dBlendField::kAlphaOperation>, cs::Blend>);
ANY360_D3D_CASE(f8236ed98, "D3DDevice_GetRenderState_BlendOpAlpha", __imp__sub_8236ED98, State<xs::Field<::any360::xdk::d3d_fields::kGetBlendOpAlpha>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetBlendOpAlpha>>);
ANY360_D3D_CASE(f8236eda8, "D3DDevice_SetRenderState_SrcBlendAlpha", __imp__sub_8236EDA8, State<xs::BlendField<::any360::xdk::D3dBlendField::kAlphaSource>, cs::Blend>);
ANY360_D3D_CASE(f8236ee18, "D3DDevice_SetRenderState_DestBlendAlpha", __imp__sub_8236EE18, State<xs::BlendField<::any360::xdk::D3dBlendField::kAlphaDestination>, cs::Blend>);
ANY360_D3D_CASE(f8236ee88, "D3DDevice_SetRenderState_SeparateAlphaBlendEnable", __imp__sub_8236EE88, State<xs::SeparateAlphaBlend, cs::Blend>);
ANY360_D3D_CASE(f8236ef88, "D3DDevice_SetRenderState_AlphaFunc", __imp__sub_8236EF88, State<xs::AlphaFunc, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236efa8, "D3DDevice_GetRenderState_AlphaFunc", __imp__sub_8236EFA8, State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kAlphaFunc>, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236efb8, "D3DDevice_SetRenderState_BlendFactor", __imp__sub_8236EFB8, State<xs::BlendFactor, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236f058, "D3DDevice_GetRenderState_BlendFactor", __imp__sub_8236F058, State<xs::GetBlendFactor, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236f180, "D3DDevice_SetRenderState_ZEnable", __imp__sub_8236F180, State<xs::ZEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236f1c0, "D3DDevice_SetRenderState_ZWriteEnable", __imp__sub_8236F1C0, State<xs::ZWriteEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236f1e0, "D3DDevice_GetRenderState_ZWriteEnable", __imp__sub_8236F1E0, State<xs::GetRenderState<::any360::xdk::D3dRenderStateRead::kZWriteEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236f1f0, "D3DDevice_SetRenderState_ZFunc", __imp__sub_8236F1F0, State<xs::Field<::any360::xdk::d3d_fields::kZFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kZFunc>>);
ANY360_D3D_CASE(f8236f218, "D3DDevice_GetRenderState_ZFunc", __imp__sub_8236F218, State<xs::Field<::any360::xdk::d3d_fields::kGetZFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetZFunc>>);
ANY360_D3D_CASE(f8236f268, "D3DDevice_SetRenderState_TwoSidedStencilMode", __imp__sub_8236F268, State<xs::Field<::any360::xdk::d3d_fields::kTwoSidedStencilMode>, cs::FieldInputs<::any360::xdk::d3d_fields::kTwoSidedStencilMode>>);
ANY360_D3D_CASE(f8236f290, "D3DDevice_GetRenderState_TwoSidedStencilMode", __imp__sub_8236F290, State<xs::Field<::any360::xdk::d3d_fields::kGetTwoSidedStencilMode>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetTwoSidedStencilMode>>);
ANY360_D3D_CASE(f8236f2a0, "D3DDevice_SetRenderState_StencilFunc", __imp__sub_8236F2A0, State<xs::Field<::any360::xdk::d3d_fields::kStencilFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilFunc>>);
ANY360_D3D_CASE(f8236f2c0, "D3DDevice_GetRenderState_StencilFunc", __imp__sub_8236F2C0, State<xs::Field<::any360::xdk::d3d_fields::kGetStencilFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetStencilFunc>>);
ANY360_D3D_CASE(f8236f2d0, "D3DDevice_SetRenderState_StencilFail", __imp__sub_8236F2D0, State<xs::Field<::any360::xdk::d3d_fields::kStencilFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilFail>>);
ANY360_D3D_CASE(f8236f2f8, "D3DDevice_GetRenderState_StencilFail", __imp__sub_8236F2F8, State<xs::Field<::any360::xdk::d3d_fields::kGetStencilFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetStencilFail>>);
ANY360_D3D_CASE(f8236f308, "D3DDevice_SetRenderState_StencilZFail", __imp__sub_8236F308, State<xs::Field<::any360::xdk::d3d_fields::kStencilZFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilZFail>>);
ANY360_D3D_CASE(f8236f330, "D3DDevice_GetRenderState_StencilZFail", __imp__sub_8236F330, State<xs::Field<::any360::xdk::d3d_fields::kGetStencilZFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetStencilZFail>>);
ANY360_D3D_CASE(f8236f340, "D3DDevice_SetRenderState_StencilPass", __imp__sub_8236F340, State<xs::Field<::any360::xdk::d3d_fields::kStencilPass>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilPass>>);
ANY360_D3D_CASE(f8236f360, "D3DDevice_GetRenderState_StencilPass", __imp__sub_8236F360, State<xs::Field<::any360::xdk::d3d_fields::kGetStencilPass>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetStencilPass>>);
ANY360_D3D_CASE(f8236f370, "D3DDevice_SetRenderState_CCW_StencilFunc", __imp__sub_8236F370, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilFunc>>);
ANY360_D3D_CASE(f8236f390, "D3DDevice_GetRenderState_CCW_StencilFunc", __imp__sub_8236F390, State<xs::Field<::any360::xdk::d3d_fields::kGetCcwStencilFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetCcwStencilFunc>>);
ANY360_D3D_CASE(f8236f3a0, "D3DDevice_SetRenderState_CCW_StencilFail", __imp__sub_8236F3A0, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilFail>>);
ANY360_D3D_CASE(f8236f3c8, "D3DDevice_GetRenderState_CCW_StencilFail", __imp__sub_8236F3C8, State<xs::Field<::any360::xdk::d3d_fields::kGetCcwStencilFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetCcwStencilFail>>);
ANY360_D3D_CASE(f8236f3d8, "D3DDevice_SetRenderState_CCW_StencilZFail", __imp__sub_8236F3D8, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilZFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilZFail>>);
ANY360_D3D_CASE(f8236f400, "D3DDevice_GetRenderState_CCW_StencilZFail", __imp__sub_8236F400, State<xs::Field<::any360::xdk::d3d_fields::kGetCcwStencilZFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetCcwStencilZFail>>);
ANY360_D3D_CASE(f8236f410, "D3DDevice_SetRenderState_CCW_StencilPass", __imp__sub_8236F410, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilPass>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilPass>>);
ANY360_D3D_CASE(f8236f430, "D3DDevice_GetRenderState_CCW_StencilPass", __imp__sub_8236F430, State<xs::Field<::any360::xdk::d3d_fields::kGetCcwStencilPass>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetCcwStencilPass>>);
ANY360_D3D_CASE(f8236f440, "D3DDevice_SetRenderState_StencilRef", __imp__sub_8236F440, State<xs::Field<::any360::xdk::d3d_fields::kStencilRef>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilRef>>);
ANY360_D3D_CASE(f8236f460, "D3DDevice_SetRenderState_StencilMask", __imp__sub_8236F460, State<xs::Field<::any360::xdk::d3d_fields::kStencilMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilMask>>);
ANY360_D3D_CASE(f8236f480, "D3DDevice_SetRenderState_StencilWriteMask", __imp__sub_8236F480, State<xs::Field<::any360::xdk::d3d_fields::kStencilWriteMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilWriteMask>>);
ANY360_D3D_CASE(f8236f4a0, "D3DDevice_SetRenderState_CCW_StencilRef", __imp__sub_8236F4A0, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilRef>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilRef>>);
ANY360_D3D_CASE(f8236f4c0, "D3DDevice_SetRenderState_CCW_StencilMask", __imp__sub_8236F4C0, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilMask>>);
ANY360_D3D_CASE(f8236f4e0, "D3DDevice_SetRenderState_CCW_StencilWriteMask", __imp__sub_8236F4E0, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilWriteMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilWriteMask>>);
ANY360_D3D_CASE(f8236f500, "D3DDevice_SetRenderState_ClipPlaneEnable", __imp__sub_8236F500, State<xs::ClipPlaneEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236f558, "D3DDevice_SetRenderState_SlopeScaleDepthBias", __imp__sub_8236F558, State<xs::SlopeScaleDepthBias, cs::RenderStateFields>);
ANY360_D3D_CASE(f8236f620, "D3DDevice_SetRenderState_DepthBias", __imp__sub_8236F620, State<xs::DepthBias, cs::DepthBias>);
ANY360_D3D_CASE(f8236f6c8, "D3DDevice_SetRenderState_MultiSampleAntiAlias", __imp__sub_8236F6C8, State<xs::Field<::any360::xdk::d3d_fields::kMultiSampleAntiAlias>, cs::FieldInputs<::any360::xdk::d3d_fields::kMultiSampleAntiAlias>>);
ANY360_D3D_CASE(f8236f6e8, "D3DDevice_GetRenderState_MultiSampleAntiAlias", __imp__sub_8236F6E8, State<xs::Field<::any360::xdk::d3d_fields::kGetMultiSampleAntiAlias>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetMultiSampleAntiAlias>>);
ANY360_D3D_CASE(f8236f938, "D3DDevice_SetRenderState_Wrap0", __imp__sub_8236F938, State<xs::Field<::any360::xdk::d3d_fields::kWrap0>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap0>>);
ANY360_D3D_CASE(f8236f958, "D3DDevice_SetRenderState_Wrap1", __imp__sub_8236F958, State<xs::Field<::any360::xdk::d3d_fields::kWrap1>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap1>>);
ANY360_D3D_CASE(f8236f980, "D3DDevice_SetRenderState_Wrap2", __imp__sub_8236F980, State<xs::Field<::any360::xdk::d3d_fields::kWrap2>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap2>>);
ANY360_D3D_CASE(f8236f9a8, "D3DDevice_SetRenderState_Wrap3", __imp__sub_8236F9A8, State<xs::Field<::any360::xdk::d3d_fields::kWrap3>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap3>>);
ANY360_D3D_CASE(f8236f9d0, "D3DDevice_SetRenderState_Wrap4", __imp__sub_8236F9D0, State<xs::Field<::any360::xdk::d3d_fields::kWrap4>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap4>>);
ANY360_D3D_CASE(f8236f9f8, "D3DDevice_SetRenderState_Wrap5", __imp__sub_8236F9F8, State<xs::Field<::any360::xdk::d3d_fields::kWrap5>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap5>>);
ANY360_D3D_CASE(f8236fa20, "D3DDevice_SetRenderState_Wrap6", __imp__sub_8236FA20, State<xs::Field<::any360::xdk::d3d_fields::kWrap6>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap6>>);
ANY360_D3D_CASE(f8236fa48, "D3DDevice_SetRenderState_Wrap7", __imp__sub_8236FA48, State<xs::Field<::any360::xdk::d3d_fields::kWrap7>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap7>>);
ANY360_D3D_CASE(f8236fa68, "D3DDevice_SetRenderState_Wrap8", __imp__sub_8236FA68, State<xs::Field<::any360::xdk::d3d_fields::kWrap8>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap8>>);
ANY360_D3D_CASE(f8236fa88, "D3DDevice_SetRenderState_Wrap9", __imp__sub_8236FA88, State<xs::Field<::any360::xdk::d3d_fields::kWrap9>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap9>>);
ANY360_D3D_CASE(f8236fab0, "D3DDevice_SetRenderState_Wrap10", __imp__sub_8236FAB0, State<xs::Field<::any360::xdk::d3d_fields::kWrap10>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap10>>);
ANY360_D3D_CASE(f8236fad8, "D3DDevice_SetRenderState_Wrap11", __imp__sub_8236FAD8, State<xs::Field<::any360::xdk::d3d_fields::kWrap11>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap11>>);
ANY360_D3D_CASE(f8236fb00, "D3DDevice_SetRenderState_Wrap12", __imp__sub_8236FB00, State<xs::Field<::any360::xdk::d3d_fields::kWrap12>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap12>>);
ANY360_D3D_CASE(f8236fb28, "D3DDevice_SetRenderState_Wrap13", __imp__sub_8236FB28, State<xs::Field<::any360::xdk::d3d_fields::kWrap13>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap13>>);
ANY360_D3D_CASE(f8236fb50, "D3DDevice_SetRenderState_Wrap14", __imp__sub_8236FB50, State<xs::Field<::any360::xdk::d3d_fields::kWrap14>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap14>>);
ANY360_D3D_CASE(f8236fb78, "D3DDevice_SetRenderState_Wrap15", __imp__sub_8236FB78, State<xs::Field<::any360::xdk::d3d_fields::kWrap15>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap15>>);
ANY360_D3D_CASE(f8236fba8, "D3DDevice_GetRenderState_Wrap1", __imp__sub_8236FBA8, State<xs::Field<::any360::xdk::d3d_fields::kGetWrap1>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetWrap1>>);
ANY360_D3D_CASE(f8236fbb8, "D3DDevice_GetRenderState_Wrap2", __imp__sub_8236FBB8, State<xs::Field<::any360::xdk::d3d_fields::kGetWrap2>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetWrap2>>);
ANY360_D3D_CASE(f8236fbc8, "D3DDevice_GetRenderState_Wrap3", __imp__sub_8236FBC8, State<xs::Field<::any360::xdk::d3d_fields::kGetWrap3>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetWrap3>>);
ANY360_D3D_CASE(f8236fbe8, "D3DDevice_GetRenderState_Wrap5", __imp__sub_8236FBE8, State<xs::Field<::any360::xdk::d3d_fields::kGetWrap5>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetWrap5>>);
ANY360_D3D_CASE(f8236fc08, "D3DDevice_GetRenderState_Wrap7", __imp__sub_8236FC08, State<xs::Field<::any360::xdk::d3d_fields::kGetWrap7>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetWrap7>>);
ANY360_D3D_CASE(f8236fc38, "D3DDevice_SetRenderState_ViewportEnable", __imp__sub_8236FC38, State<xs::ViewportEnable, cs::ViewportEnable>);
ANY360_D3D_CASE(f82370028, "D3DDevice_SetRenderState_PrimitiveResetEnable", __imp__sub_82370028, State<xs::Field<::any360::xdk::d3d_fields::kPrimitiveResetEnable>, cs::FieldInputs<::any360::xdk::d3d_fields::kPrimitiveResetEnable>>);
ANY360_D3D_CASE(f82370048, "D3DDevice_GetRenderState_PrimitiveResetEnable", __imp__sub_82370048, State<xs::Field<::any360::xdk::d3d_fields::kGetPrimitiveResetEnable>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetPrimitiveResetEnable>>);
ANY360_D3D_CASE(f82370058, "D3DDevice_SetRenderState_PrimitiveResetIndex", __imp__sub_82370058, State<xs::Field<::any360::xdk::d3d_fields::kPrimitiveResetIndex>, cs::FieldInputs<::any360::xdk::d3d_fields::kPrimitiveResetIndex>>);
ANY360_D3D_CASE(f82370080, "D3DDevice_SetRenderState_AlphaToMaskEnable", __imp__sub_82370080, State<xs::Field<::any360::xdk::d3d_fields::kAlphaToMaskEnable>, cs::FieldInputs<::any360::xdk::d3d_fields::kAlphaToMaskEnable>>);
ANY360_D3D_CASE(f823700a0, "D3DDevice_GetRenderState_AlphaToMaskEnable", __imp__sub_823700A0, State<xs::Field<::any360::xdk::d3d_fields::kGetAlphaToMaskEnable>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetAlphaToMaskEnable>>);
ANY360_D3D_CASE(f823700b0, "D3DDevice_SetRenderState_AlphaToMaskOffsets", __imp__sub_823700B0, State<xs::Field<::any360::xdk::d3d_fields::kAlphaToMaskOffsets>, cs::FieldInputs<::any360::xdk::d3d_fields::kAlphaToMaskOffsets>>);
ANY360_D3D_CASE(f82370238, "D3D_SetHiZControlBit3", __imp__sub_82370238, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlBit3>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlBit3>>);
ANY360_D3D_CASE(f82370258, "D3D_GetHiZControlBit3", __imp__sub_82370258, State<xs::Field<::any360::xdk::d3d_fields::kGetHiZControlBit3>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetHiZControlBit3>>);
ANY360_D3D_CASE(f82370268, "D3D_SetHiZControlBit2", __imp__sub_82370268, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlBit2>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlBit2>>);
ANY360_D3D_CASE(f82370288, "D3D_GetHiZControlBit2", __imp__sub_82370288, State<xs::Field<::any360::xdk::d3d_fields::kGetHiZControlBit2>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetHiZControlBit2>>);
ANY360_D3D_CASE(f82370298, "D3D_SetHiZControlBit5", __imp__sub_82370298, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlBit5>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlBit5>>);
ANY360_D3D_CASE(f823702b8, "D3D_GetHiZControlBit5", __imp__sub_823702B8, State<xs::Field<::any360::xdk::d3d_fields::kGetHiZControlBit5>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetHiZControlBit5>>);
ANY360_D3D_CASE(f823702c8, "D3D_SetHiZControlByte1", __imp__sub_823702C8, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlByte1>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlByte1>>);
ANY360_D3D_CASE(f82370318, "D3DDevice_SetSamplerState_MinFilter", __imp__sub_82370318, State<xs::SamplerFilter<false>, cs::SamplerFilter>);
ANY360_D3D_CASE(f82370408, "D3DDevice_SetSamplerState_LodByteBit1", __imp__sub_82370408, State<xs::SamplerLodFlag<1>, cs::SamplerStates>);
ANY360_D3D_CASE(f823704a0, "D3DDevice_SetSamplerState_MagFilter", __imp__sub_823704A0, State<xs::SamplerFilter<true>, cs::SamplerFilter>);
ANY360_D3D_CASE(f82370590, "D3DDevice_SetSamplerState_LodByteBit0", __imp__sub_82370590, State<xs::SamplerLodFlag<0>, cs::SamplerStates>);
ANY360_D3D_CASE(f82370628, "D3DDevice_SetSamplerState_MipFilter", __imp__sub_82370628, State<xs::Field<::any360::xdk::d3d_fields::kMipFilter>, cs::FieldInputs<::any360::xdk::d3d_fields::kMipFilter>>);
ANY360_D3D_CASE(f82370668, "D3DDevice_GetSamplerState_MipFilter", __imp__sub_82370668, State<xs::Field<::any360::xdk::d3d_fields::kGetMipFilter>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetMipFilter>>);
ANY360_D3D_CASE(f82370718, "D3DDevice_SetSamplerState_MaxAnisotropy", __imp__sub_82370718, State<xs::SamplerAnisotropy, cs::SamplerStates>);
ANY360_D3D_CASE(f82370780, "D3DDevice_GetSamplerState_MaxAnisotropy", __imp__sub_82370780, State<xs::Field<::any360::xdk::d3d_fields::kGetMaxAnisotropy>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetMaxAnisotropy>>);
ANY360_D3D_CASE(f82370948, "D3DDevice_GetSamplerState_MaxMipLevel", __imp__sub_82370948, State<xs::Field<::any360::xdk::d3d_fields::kGetMaxMipLevel>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetMaxMipLevel>>);
ANY360_D3D_CASE(f823709d8, "D3DDevice_SetSamplerState_BorderColor", __imp__sub_823709D8, State<xs::Field<::any360::xdk::d3d_fields::kBorderColor>, cs::FieldInputs<::any360::xdk::d3d_fields::kBorderColor>>);
ANY360_D3D_CASE(f82370a28, "D3DDevice_GetSamplerState_BorderColor", __imp__sub_82370A28, State<xs::Field<::any360::xdk::d3d_fields::kGetBorderColor>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetBorderColor>>);
ANY360_D3D_CASE(f82370a48, "D3DDevice_SetSamplerState_AddressU", __imp__sub_82370A48, State<xs::Field<::any360::xdk::d3d_fields::kAddressU>, cs::FieldInputs<::any360::xdk::d3d_fields::kAddressU>>);
ANY360_D3D_CASE(f82370a80, "D3DDevice_GetSamplerState_AddressU", __imp__sub_82370A80, State<xs::Field<::any360::xdk::d3d_fields::kGetAddressU>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetAddressU>>);
ANY360_D3D_CASE(f82370a98, "D3DDevice_SetSamplerState_AddressV", __imp__sub_82370A98, State<xs::Field<::any360::xdk::d3d_fields::kAddressV>, cs::FieldInputs<::any360::xdk::d3d_fields::kAddressV>>);
ANY360_D3D_CASE(f82370ad0, "D3DDevice_GetSamplerState_AddressV", __imp__sub_82370AD0, State<xs::Field<::any360::xdk::d3d_fields::kGetAddressV>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetAddressV>>);
ANY360_D3D_CASE(f82370ae8, "D3DDevice_SetSamplerState_AddressW", __imp__sub_82370AE8, State<xs::Field<::any360::xdk::d3d_fields::kAddressW>, cs::FieldInputs<::any360::xdk::d3d_fields::kAddressW>>);
ANY360_D3D_CASE(f82370b20, "D3DDevice_GetSamplerState_AddressW", __imp__sub_82370B20, State<xs::Field<::any360::xdk::d3d_fields::kGetAddressW>, cs::FieldInputs<::any360::xdk::d3d_fields::kGetAddressW>>);
ANY360_D3D_CASE(f82370b38, "D3DDevice_SetSamplerState_TrilinearThreshold", __imp__sub_82370B38, State<xs::Field<::any360::xdk::d3d_fields::kTrilinearThreshold>, cs::FieldInputs<::any360::xdk::d3d_fields::kTrilinearThreshold>>);
ANY360_D3D_CASE(f82370b90, "D3DDevice_SetSamplerState_HGradientExpAdjust", __imp__sub_82370B90, State<xs::Field<::any360::xdk::d3d_fields::kHGradientExpAdjust>, cs::FieldInputs<::any360::xdk::d3d_fields::kHGradientExpAdjust>>);
ANY360_D3D_CASE(f82370be8, "D3DDevice_SetSamplerState_VGradientExpAdjust", __imp__sub_82370BE8, State<xs::Field<::any360::xdk::d3d_fields::kVGradientExpAdjust>, cs::FieldInputs<::any360::xdk::d3d_fields::kVGradientExpAdjust>>);
ANY360_D3D_CASE(f82370c40, "D3D_SetSamplerForceBorderWToMax", __imp__sub_82370C40, State<xs::Field<::any360::xdk::d3d_fields::kForceBorderWToMax>, cs::FieldInputs<::any360::xdk::d3d_fields::kForceBorderWToMax>>);
ANY360_D3D_CASE(f82370cf8, "D3D_ApplyScissor", __imp__sub_82370CF8, State<xs::ApplyScissor, cs::Viewports<0>>);
ANY360_D3D_CASE(f82370e48, "D3DDevice_SetStreamSource", __imp__sub_82370E48, State<xs::SetStreamSource, cs::Stream>);
ANY360_D3D_CASE(f82370f68, "D3DDevice_SetVertexDeclaration", __imp__sub_82370F68, State<xs::SetVertexDeclaration, cs::VertexDeclaration>);
ANY360_D3D_CASE(f82371348, "D3D_SetViewportFloats", __imp__sub_82371348, State<xs::ViewportFloats, cs::Viewports<1>>);
ANY360_D3D_CASE(f823715c0, "D3DDevice_SetViewport", __imp__sub_823715C0, State<xs::Viewport, cs::Viewports<2>>);
ANY360_D3D_CASE(f82376fe8, "D3D_FlushCpuCacheRange", __imp__sub_82376FE8, State<xs::FlushCpuRange, cs::FlushRange>);
ANY360_D3D_CASE(f82382928, "D3D dirty words", __imp__sub_82382928, DirtyUpload<48, true>);
ANY360_D3D_CASE(f82382cc8, "D3D dirty constants", __imp__sub_82382CC8, DirtyUpload<48, false>);
ANY360_D3D_CASE(crt_sptype, "_sptype", __imp__sub_8241D030, CrtDoubleToR3<&::any360::xdk::CrtSptype>);
ANY360_D3D_CASE(crt_wcscmp, "wcscmp", __imp__sub_824171C0, CrtWcscmpCase);
ANY360_D3D_CASE(crt_wcslen, "wcslen", __imp__sub_82416948, CrtWcslenCase);
ANY360_D3D_CASE(crt_strrchr, "strrchr", __imp__sub_82416970, CrtStrrchrCase);
ANY360_D3D_CASE(crt_tolower, "tolower", __imp__sub_8241DE18, CrtTolowerCase);
ANY360_D3D_CASE(crt_toupper, "toupper", __imp__sub_82757FC0, CrtToupperCase);
ANY360_D3D_CASE(crt_wcschr, "wcschr", __imp__sub_82803C98, CrtWcschrCase);
ANY360_D3D_CASE(xaudio_fill_256, "XAudio fill 256", __imp__sub_823F3E08, XAudioFillCase<256>);
ANY360_D3D_CASE(xaudio_fill_512, "XAudio fill 512", __imp__sub_823F3CD0, XAudioFillCase<512>);
ANY360_D3D_CASE(xaudio_fill_1024, "XAudio fill 1024", __imp__sub_823F3E70, XAudioFillCase<1024>);
ANY360_D3D_CASE(xaudio_fill_2048, "XAudio fill 2048", __imp__sub_823F3DA0, XAudioFillCase<2048>);
ANY360_D3D_CASE(xaudio_fill_4096, "XAudio fill 4096", __imp__sub_823F3ED8, XAudioFillCase<4096>);
}  // namespace
