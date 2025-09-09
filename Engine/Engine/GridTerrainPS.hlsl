struct PS_INPUT
{
    float4 posH : SV_POSITION; // Transformed position
    float4 posWorld : POSITION;
};

float4 mainPS(PS_INPUT input) : SV_Target
{
    // 설정
    float gridScale = 1.0; // 격자 간격 (1 단위)
    float lineWidth = 0.01; // 선 두께
    float4 lineColor = float4(0.25, 0.25, 0.25, 1.0); // 격자선 색

    // y=0 plane 위 월드 xz 사용
    float2 g = input.posWorld.xz * gridScale;

    // 셀 중심에서의 거리 (0.5 기준)
    float2 cell = 0.5 - abs(frac(g) - 0.5);
    float distToLine = min(cell.x, cell.y);

    // AA 제거: 단순 비교로 선 여부 결정
    float edge = (distToLine < lineWidth) ? 1.0 : 0.0;
    
    if(edge == 0)
    {
        discard;
    }
    
    return lineColor * edge;
}