/* ------------------------------------------------------------------------- */
/*!
 *  \file       rectangle.hlsl
 *  \brief      矩形用シェーダ
 *  \date       Since: November 18, 2019. 11:18:22 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

//! 変換行列
cbuffer CBViewMatrix : register(b0)
{
    matrix view;    //!< ビュー行列
};

//! 描画アトリビュート
struct Attribute
{
    float4 offset;      //!< オフセット（xyのみ使用）
    float4 scale;       //!< スケール（xyのみ使用）
    float4 color;       //!< 色
    float  rotate;      //!< 回転角度
    float2 pivot;       //!< 回転ピボット
    float  unused;      //!< 未使用
};

//! アトリビュート用定数バッファ
cbuffer CBAttribute : register(b1)
{
    Attribute attribute[ATTRIBUTE_SIZE];
};

//! 頂点シェーダの入力
struct VS_INPUT
{
    float2 position : POSITION;
};

//! ピクセルシェーダの入力
struct PS_INPUT
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
};


/* ------------------------------------------------------------------------- */
/*!
 *  \brief      頂点シェーダ
 */
/* ------------------------------------------------------------------------- */
PS_INPUT VS_FUNCTION(VS_INPUT input, uint instID : SV_InstanceID)
{
    PS_INPUT output = (PS_INPUT)0;
    Attribute attr = attribute[instID];

    float4x4 trMatrix =
    {
        cos(attr.rotate), sin(-attr.rotate), 0.0f, 0.0f,
        sin(attr.rotate), cos(attr.rotate), 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        attr.offset.x, attr.offset.y, 0.0f, 1.0f
    };

    output.position = mul(view, mul(float4(
                                        (input.position.x - attr.pivot.x) * attr.scale.x,
                                        (input.position.y - attr.pivot.y) * attr.scale.y,
                                        0.0f,
                                        1.0f), trMatrix));
    output.color = attr.color;

    return output;
}


/* ------------------------------------------------------------------------- */
/*!
 *  \brief      ピクセルシェーダ
 */
/* ------------------------------------------------------------------------- */
float4 PS(PS_INPUT input) : SV_Target
{
    return input.color;
}

// vim: et ts=4 sw=4 sts=4
