inline void generate_circle(const CircleH& c, std::vector<float>& vertices, std::vector<uint32_t>& indices) {
    
    vertices.reserve(c.n_v * 3 + 1);
    indices.reserve(c.n_v * 3);

    // Center vertex
    vertices.emplace_back(c.h);
    vertices.emplace_back(c.k);
    vertices.emplace_back(0.f);

    float t {0};
    float s {2 * glm::pi<float>() / c.n_v};
    for (size_t i = 0; i < c.n_v; ++i)
    {
        vertices.emplace_back(c.h + c.r * std::cos(t));
        vertices.emplace_back(c.k + c.r * std::sin(t));
        vertices.emplace_back(0.f);

        t += s;
    }

    for (size_t i = 0; i < c.n_v - 1; i++)
    {
        indices.emplace_back(0);
        indices.emplace_back(i + 1);
        indices.emplace_back(i + 2);
    }

    indices.emplace_back(0);
    indices.emplace_back(c.n_v);
    indices.emplace_back(1);
}