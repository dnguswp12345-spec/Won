struct PS_Output_Single
{
    //이게 시멘틱
    //SV_TARGET 이렇게 이름만 적으면 뒤에 0이 생략된다. 
    //SV_* 이런애들은 시스템 시멘틱
    //시스템 시멘틱은 값을 읽거나 혹은 대입
    //연산x
    float4 Color : SV_TARGET;
};


//register(b0), register(b1)
cbuffer Transform : register(b0)
{
    matrix gWorld;
    matrix gView;
    matrix gProj;
    matrix gWV; // _world * _view 
    matrix gWVP; // _world * _view * _proj
}

cbuffer Color : register(b0)
{
    float4 gColor;
}

cbuffer Material : register(b1)
{
    float4 gMtrlBaseColor;
    float gMtrlOpacity;
    int gMtrlTextureWidth;
    int gMatlTextureHeight;
    float gEmpty;
}

SamplerState gBaseSample : register(s0);

Texture2D gBaseTexture : register(t0);

